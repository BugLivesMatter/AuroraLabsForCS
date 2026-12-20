// Диктофон: запись, пауза, таймер и список сохранённых записей.
// SPDX-License-Identifier: BSD-3-Clause

#include "recorder.h"

#include <QAudioEncoderSettings>
#include <QAudioRecorder>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMultimedia>
#include <QSet>
#include <QStandardPaths>
#include <QUrl>
#include <QVideoEncoderSettings>

#include <algorithm>

namespace {

QString formatFileSize(qint64 bytes)
{
    if (bytes < 1024)
        return QStringLiteral("%1 Б").arg(bytes);
    if (bytes < 1024 * 1024)
        return QStringLiteral("%1 КБ").arg(QString::number(bytes / 1024.0, 'f', 1));
    return QStringLiteral("%1 МБ").arg(QString::number(bytes / (1024.0 * 1024.0), 'f', 1));
}

} // namespace

Recorder::Recorder(QObject *parent)
    : QObject(parent)
    , m_recorder(new QAudioRecorder(this))
    , m_state(QStringLiteral("stopped"))
    , m_accumulatedMs(0)
    , m_currentMs(0)
    , m_finalizeRetries(0)
    , m_recording(false)
    , m_paused(false)
    , m_waitingForFinalize(false)
    , m_discardFile(false)
{
    // Записи складываем в ~/Documents/Recordings (разрешение Documents).
    const QString documents = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (!documents.isEmpty())
        m_storageDir = documents + QStringLiteral("/Recordings");

    QDir dir;
    const bool storageReady = !m_storageDir.isEmpty()
            && dir.mkpath(m_storageDir)
            && QFileInfo(m_storageDir).isWritable();

    if (!storageReady) {
        const QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        m_storageDir = (appData.isEmpty() ? QDir::homePath() + QStringLiteral("/.dictaphone") : appData)
                + QStringLiteral("/Recordings");
        dir.mkpath(m_storageDir);
    }

    // Служебный файл с длительностями записей лежит рядом с ними.
    // Так он гарантированно доступен приложению по разрешению Documents.
    m_indexFile = m_storageDir + QStringLiteral("/.recordings.json");

    m_elapsedTimer.setInterval(200);
    m_elapsedTimer.setTimerType(Qt::PreciseTimer);
    connect(&m_elapsedTimer, &QTimer::timeout, this, &Recorder::updateElapsed);

    m_finalizeTimer.setSingleShot(true);
    connect(&m_finalizeTimer, &QTimer::timeout, this, &Recorder::finalizeNow);

    connect(m_recorder, &QMediaRecorder::stateChanged, this, &Recorder::onRecorderStateChanged);
    connect(m_recorder, &QMediaRecorder::statusChanged, this, &Recorder::onRecorderStatusChanged);
    connect(m_recorder,
            static_cast<void (QMediaRecorder::*)(QMediaRecorder::Error)>(&QMediaRecorder::error),
            this, &Recorder::onRecorderError);

    configureRecorder();
    connect(qApp, &QCoreApplication::aboutToQuit, this, &Recorder::stop);

    refreshFromDisk();
}

Recorder::~Recorder()
{
    if (m_recording)
        m_recorder->stop();
}

QString Recorder::state() const
{
    return m_state;
}

QString Recorder::stateText() const
{
    if (m_state == QLatin1String("recording"))
        return QStringLiteral("Идёт запись");
    if (m_state == QLatin1String("paused"))
        return QStringLiteral("Пауза");
    return QStringLiteral("Готов к записи");
}

bool Recorder::active() const
{
    return m_state != QLatin1String("stopped");
}

qint64 Recorder::elapsedMs() const
{
    return m_currentMs;
}

QString Recorder::elapsedText() const
{
    return formatDuration(m_currentMs);
}

QVariantList Recorder::recordings() const
{
    return m_recordings;
}

QString Recorder::storagePath() const
{
    return m_storageDir;
}

QString Recorder::lastError() const
{
    return m_lastError;
}

QString Recorder::formatDuration(qint64 milliseconds)
{
    if (milliseconds < 0)
        milliseconds = 0;

    const qint64 totalSeconds = milliseconds / 1000;
    const int seconds = int(totalSeconds % 60);
    const int minutes = int((totalSeconds / 60) % 60);
    const int hours = int(totalSeconds / 3600);

    if (hours > 0) {
        return QStringLiteral("%1:%2:%3")
                .arg(hours)
                .arg(minutes, 2, 10, QLatin1Char('0'))
                .arg(seconds, 2, 10, QLatin1Char('0'));
    }

    return QStringLiteral("%1:%2")
            .arg(minutes, 2, 10, QLatin1Char('0'))
            .arg(seconds, 2, 10, QLatin1Char('0'));
}

void Recorder::start()
{
    if (m_waitingForFinalize) {
        setLastError(QStringLiteral("Подождите, сохраняется предыдущая запись"));
        return;
    }

    if (m_recording || m_state != QLatin1String("stopped"))
        return;

    clearError();

    if (!QDir().mkpath(m_storageDir)) {
        setLastError(QStringLiteral("Не удалось создать папку для записей"));
        return;
    }

    configureRecorder();

    m_outputFile = buildOutputFile();
    if (!m_recorder->setOutputLocation(QUrl::fromLocalFile(m_outputFile))) {
        setLastError(QStringLiteral("Не удалось выбрать файл для записи"));
        m_outputFile.clear();
        return;
    }

    m_accumulatedMs = 0;
    m_currentMs = 0;
    m_finalizeRetries = 0;
    m_recording = true;
    m_paused = false;
    m_discardFile = false;
    m_waitingForFinalize = false;
    emit elapsedChanged();

    m_recorder->record();

    // Если сервис записи недоступен, QAudioRecorder сразу вернётся в StoppedState.
    if (m_recorder->state() != QMediaRecorder::RecordingState || !m_recording) {
        if (m_recording) {
            m_recording = false;
            m_waitingForFinalize = false;
            m_recorder->stop();
            QFile::remove(m_outputFile);
            m_outputFile.clear();
            setState(QStringLiteral("stopped"));
            if (m_lastError.isEmpty())
                setLastError(QStringLiteral("Не удалось начать запись. Проверьте доступ к микрофону."));
        }
        return;
    }

    m_segmentTimer.start();
    m_elapsedTimer.start();
    setState(QStringLiteral("recording"));
}

void Recorder::pause()
{
    if (!m_recording || m_paused || m_waitingForFinalize)
        return;

    if (m_segmentTimer.isValid())
        m_accumulatedMs += m_segmentTimer.elapsed();

    m_currentMs = m_accumulatedMs;
    emit elapsedChanged();

    m_recorder->pause();

    if (m_recorder->state() == QMediaRecorder::PausedState) {
        m_paused = true;
        m_segmentTimer.invalidate();
        m_elapsedTimer.stop();
        setState(QStringLiteral("paused"));
    } else {
        // Устройство не поддержало паузу — продолжаем считать время с этого места.
        m_segmentTimer.start();
        setLastError(QStringLiteral("Пауза не поддерживается устройством"));
    }
}

void Recorder::resume()
{
    if (!m_recording || !m_paused || m_waitingForFinalize)
        return;

    m_recorder->record();

    if (m_recorder->state() == QMediaRecorder::RecordingState) {
        m_paused = false;
        m_segmentTimer.start();
        m_elapsedTimer.start();
        setState(QStringLiteral("recording"));
    } else if (m_recording) {
        setLastError(QStringLiteral("Не удалось продолжить запись"));
    }
}

void Recorder::stop()
{
    if (!m_recording) {
        if (m_state != QLatin1String("stopped"))
            setState(QStringLiteral("stopped"));
        return;
    }

    if (m_segmentTimer.isValid())
        m_accumulatedMs += m_segmentTimer.elapsed();

    m_segmentTimer.invalidate();
    m_elapsedTimer.stop();
    m_recording = false;
    m_paused = false;
    m_currentMs = 0;
    emit elapsedChanged();
    setState(QStringLiteral("stopped"));

    m_waitingForFinalize = true;
    m_discardFile = false;
    m_finalizeRetries = 0;
    scheduleFinalize(800);

    m_recorder->stop();
}

void Recorder::refresh()
{
    refreshFromDisk();
}

void Recorder::clearError()
{
    setLastError(QString());
}

bool Recorder::removeRecording(const QString &filePath)
{
    if (m_recording || m_waitingForFinalize)
        return false;

    const QFileInfo info(filePath);
    const QString path = info.absoluteFilePath();
    const QString root = QDir(m_storageDir).absolutePath() + QLatin1Char('/');

    // Удалять можно только файлы из папки диктофона.
    if (!path.startsWith(root))
        return false;

    bool removed = true;
    if (info.exists())
        removed = QFile::remove(path);

    m_durations.remove(path);
    saveIndex();
    refreshFromDisk();
    return removed;
}

void Recorder::updateElapsed()
{
    if (!m_recording || m_paused || !m_segmentTimer.isValid())
        return;

    const qint64 value = m_accumulatedMs + m_segmentTimer.elapsed();
    if (value == m_currentMs)
        return;

    m_currentMs = value;
    emit elapsedChanged();
}

void Recorder::onRecorderError(QMediaRecorder::Error error)
{
    Q_UNUSED(error)

    const QString message = m_recorder->errorString().isEmpty()
            ? QStringLiteral("Не удалось записать звук")
            : m_recorder->errorString();
    setLastError(message);

    if (m_recording) {
        if (m_segmentTimer.isValid())
            m_accumulatedMs += m_segmentTimer.elapsed();

        m_segmentTimer.invalidate();
        m_elapsedTimer.stop();
        m_recording = false;
        m_paused = false;
        m_currentMs = 0;
        emit elapsedChanged();
        setState(QStringLiteral("stopped"));

        m_waitingForFinalize = true;
        m_discardFile = true;
        m_finalizeRetries = 0;
        scheduleFinalize(500);
    } else if (m_waitingForFinalize) {
        // Ошибка при финализации — сохранять повреждённый файл не будем.
        m_discardFile = true;
    }

    if (m_recorder->state() != QMediaRecorder::StoppedState)
        m_recorder->stop();
}

void Recorder::onRecorderStatusChanged(QMediaRecorder::Status status)
{
    if (m_waitingForFinalize && status == QMediaRecorder::LoadedStatus)
        finalizeNow();
}

void Recorder::onRecorderStateChanged(QMediaRecorder::State state)
{
    if (state == QMediaRecorder::StoppedState && m_waitingForFinalize)
        scheduleFinalize(300);
}

void Recorder::finalizeNow()
{
    if (!m_waitingForFinalize)
        return;

    QString path = m_recorder->actualLocation().toLocalFile();
    if (path.isEmpty())
        path = m_outputFile;

    const QFileInfo info(path);
    const bool tooSmall = path.isEmpty() || !info.exists() || info.size() < 100;
    const bool stillFinalizing = m_recorder->status() == QMediaRecorder::FinalizingStatus;

    // Даём GStreamer время дописать WAV-заголовок и данные.
    if ((tooSmall || stillFinalizing) && !m_discardFile && m_finalizeRetries < 5) {
        ++m_finalizeRetries;
        scheduleFinalize(300);
        return;
    }

    m_finalizeTimer.stop();
    m_waitingForFinalize = false;
    m_finalizeRetries = 0;
    const qint64 duration = m_accumulatedMs;
    m_accumulatedMs = 0;

    if (m_discardFile) {
        if (!path.isEmpty() && QFileInfo::exists(path))
            QFile::remove(path);
        m_discardFile = false;
        m_outputFile.clear();
        return;
    }

    if (tooSmall) {
        if (!path.isEmpty() && QFileInfo::exists(path))
            QFile::remove(path);
        m_outputFile.clear();
        setLastError(QStringLiteral("Запись не сохранилась: файл пуст"));
        return;
    }

    m_outputFile.clear();
    addRecording(path, duration);
    clearError();
    emit recordingSaved(path);
}

void Recorder::setState(const QString &state)
{
    if (m_state == state)
        return;

    m_state = state;
    emit stateChanged();
}

void Recorder::setLastError(const QString &message)
{
    if (m_lastError == message)
        return;

    m_lastError = message;
    emit lastErrorChanged();

    if (!message.isEmpty())
        emit errorOccurred(message);
}

void Recorder::configureRecorder()
{
    // На Авроре звук идёт через PulseAudio.
    const QStringList inputs = m_recorder->audioInputs();
    if (!inputs.isEmpty()) {
        QString selected = m_recorder->defaultAudioInput();
        if (inputs.contains(QStringLiteral("pulseaudio:")))
            selected = QStringLiteral("pulseaudio:");
        else if (selected.isEmpty())
            selected = inputs.first();
        m_recorder->setAudioInput(selected);
    }

    // PCM/WAV поддерживается штатным GStreamer-бэкендом Авроры.
    QAudioEncoderSettings settings;
    settings.setCodec(QStringLiteral("audio/PCM"));
    settings.setSampleRate(16000);
    settings.setChannelCount(1);
    settings.setQuality(QMultimedia::HighQuality);
    settings.setEncodingMode(QMultimedia::ConstantQualityEncoding);

    m_recorder->setEncodingSettings(settings, QVideoEncoderSettings(), QStringLiteral("wav"));
}

QString Recorder::buildOutputFile() const
{
    const QString stamp = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss"));
    const QString base = QDir(m_storageDir).absoluteFilePath(QStringLiteral("record_") + stamp);

    QString path = base + QStringLiteral(".wav");
    int suffix = 1;
    while (QFileInfo::exists(path)) {
        path = base + QStringLiteral("_") + QString::number(suffix++)
                + QStringLiteral(".wav");
    }
    return path;
}

void Recorder::loadIndex()
{
    m_durations.clear();

    QFile file(m_indexFile);
    if (!file.open(QIODevice::ReadOnly))
        return;

    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    const QJsonArray items = document.object().value(QStringLiteral("recordings")).toArray();

    for (int i = 0; i < items.size(); ++i) {
        const QJsonObject item = items.at(i).toObject();
        const QString path = item.value(QStringLiteral("path")).toString();
        const qint64 duration = qint64(item.value(QStringLiteral("duration")).toDouble());
        if (!path.isEmpty())
            m_durations.insert(path, duration);
    }
}

void Recorder::saveIndex()
{
    QJsonArray items;
    for (QHash<QString, qint64>::const_iterator it = m_durations.constBegin();
         it != m_durations.constEnd(); ++it) {
        QJsonObject item;
        item.insert(QStringLiteral("path"), it.key());
        item.insert(QStringLiteral("duration"), double(it.value()));
        items.append(item);
    }

    QJsonObject root;
    root.insert(QStringLiteral("recordings"), items);

    QFile file(m_indexFile);
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
}

void Recorder::refreshFromDisk()
{
    loadIndex();

    const QDir storage(m_storageDir);
    const QStringList filters = QStringList()
            << QStringLiteral("*.wav")
            << QStringLiteral("*.m4a")
            << QStringLiteral("*.mp3")
            << QStringLiteral("*.ogg")
            << QStringLiteral("*.flac");

    QFileInfoList files = storage.entryInfoList(filters, QDir::Files | QDir::Readable);
    std::sort(files.begin(), files.end(), [](const QFileInfo &left, const QFileInfo &right) {
        return left.lastModified() > right.lastModified();
    });

    QVariantList items;
    QSet<QString> existingPaths;

    for (int i = 0; i < files.size(); ++i) {
        const QFileInfo &info = files.at(i);
        const QString path = info.absoluteFilePath();
        existingPaths.insert(path);

        const qint64 duration = m_durations.value(path, 0);

        QVariantMap item;
        item.insert(QStringLiteral("filePath"), path);
        item.insert(QStringLiteral("fileUrl"), QUrl::fromLocalFile(path).toString());
        item.insert(QStringLiteral("fileName"), info.fileName());
        item.insert(QStringLiteral("durationMs"), duration);
        item.insert(QStringLiteral("durationText"),
                    duration > 0 ? formatDuration(duration) : QStringLiteral("--:--"));
        item.insert(QStringLiteral("dateText"),
                    info.lastModified().toString(QStringLiteral("dd.MM.yyyy HH:mm:ss")));
        item.insert(QStringLiteral("sizeText"), formatFileSize(info.size()));
        items.append(item);
    }

    bool indexChanged = false;
    for (QHash<QString, qint64>::iterator it = m_durations.begin(); it != m_durations.end();) {
        if (!existingPaths.contains(it.key())) {
            it = m_durations.erase(it);
            indexChanged = true;
        } else {
            ++it;
        }
    }

    if (indexChanged)
        saveIndex();

    m_recordings = items;
    emit recordingsChanged();
}

void Recorder::addRecording(const QString &filePath, qint64 duration)
{
    const QString path = QFileInfo(filePath).absoluteFilePath();
    m_durations.insert(path, duration);
    saveIndex();
    refreshFromDisk();
}

void Recorder::scheduleFinalize(int delayMs)
{
    if (m_waitingForFinalize)
        m_finalizeTimer.start(delayMs);
}
