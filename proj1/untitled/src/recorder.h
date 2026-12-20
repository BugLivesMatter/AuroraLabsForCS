// Диктофон: запись, пауза, таймер и список сохранённых записей.
// SPDX-License-Identifier: BSD-3-Clause

#ifndef RECORDER_H
#define RECORDER_H

#include <QElapsedTimer>
#include <QHash>
#include <QMediaRecorder>
#include <QObject>
#include <QTimer>
#include <QVariantList>

class QAudioRecorder;

class Recorder : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString state READ state NOTIFY stateChanged)
    Q_PROPERTY(QString stateText READ stateText NOTIFY stateChanged)
    Q_PROPERTY(bool active READ active NOTIFY stateChanged)
    Q_PROPERTY(qint64 elapsedMs READ elapsedMs NOTIFY elapsedChanged)
    Q_PROPERTY(QString elapsedText READ elapsedText NOTIFY elapsedChanged)
    Q_PROPERTY(QVariantList recordings READ recordings NOTIFY recordingsChanged)
    Q_PROPERTY(QString storagePath READ storagePath CONSTANT)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)

public:
    explicit Recorder(QObject *parent = nullptr);
    ~Recorder() override;

    QString state() const;
    QString stateText() const;
    bool active() const;
    qint64 elapsedMs() const;
    QString elapsedText() const;
    QVariantList recordings() const;
    QString storagePath() const;
    QString lastError() const;

    static QString formatDuration(qint64 milliseconds);

public slots:
    void start();
    void pause();
    void resume();
    void stop();
    void refresh();
    void clearError();

    bool removeRecording(const QString &filePath);

signals:
    void stateChanged();
    void elapsedChanged();
    void recordingsChanged();
    void lastErrorChanged();
    void errorOccurred(const QString &message);
    void recordingSaved(const QString &filePath);

private slots:
    void updateElapsed();
    void onRecorderError(QMediaRecorder::Error error);
    void onRecorderStatusChanged(QMediaRecorder::Status status);
    void onRecorderStateChanged(QMediaRecorder::State state);
    void finalizeNow();

private:
    void setState(const QString &state);
    void setLastError(const QString &message);
    void configureRecorder();
    QString buildOutputFile() const;
    void loadIndex();
    void saveIndex();
    void refreshFromDisk();
    void addRecording(const QString &filePath, qint64 duration);
    void scheduleFinalize(int delayMs);

    QAudioRecorder *m_recorder;
    QTimer m_elapsedTimer;
    QTimer m_finalizeTimer;
    QElapsedTimer m_segmentTimer;
    QString m_state;
    QString m_outputFile;
    QString m_storageDir;
    QString m_indexFile;
    QString m_lastError;
    QVariantList m_recordings;
    QHash<QString, qint64> m_durations;
    qint64 m_accumulatedMs;
    qint64 m_currentMs;
    int m_finalizeRetries;
    bool m_recording;
    bool m_paused;
    bool m_waitingForFinalize;
    bool m_discardFile;
};

#endif // RECORDER_H
