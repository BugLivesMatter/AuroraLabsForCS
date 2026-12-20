/****************************************************************************
** Meta object code from reading C++ file 'recorder.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.6.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "src/recorder.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'recorder.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.6.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_Recorder_t {
    QByteArrayData data[35];
    char stringdata0[425];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Recorder_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Recorder_t qt_meta_stringdata_Recorder = {
    {
QT_MOC_LITERAL(0, 0, 8), // "Recorder"
QT_MOC_LITERAL(1, 9, 12), // "stateChanged"
QT_MOC_LITERAL(2, 22, 0), // ""
QT_MOC_LITERAL(3, 23, 14), // "elapsedChanged"
QT_MOC_LITERAL(4, 38, 17), // "recordingsChanged"
QT_MOC_LITERAL(5, 56, 16), // "lastErrorChanged"
QT_MOC_LITERAL(6, 73, 13), // "errorOccurred"
QT_MOC_LITERAL(7, 87, 7), // "message"
QT_MOC_LITERAL(8, 95, 14), // "recordingSaved"
QT_MOC_LITERAL(9, 110, 8), // "filePath"
QT_MOC_LITERAL(10, 119, 5), // "start"
QT_MOC_LITERAL(11, 125, 5), // "pause"
QT_MOC_LITERAL(12, 131, 6), // "resume"
QT_MOC_LITERAL(13, 138, 4), // "stop"
QT_MOC_LITERAL(14, 143, 7), // "refresh"
QT_MOC_LITERAL(15, 151, 10), // "clearError"
QT_MOC_LITERAL(16, 162, 15), // "removeRecording"
QT_MOC_LITERAL(17, 178, 13), // "updateElapsed"
QT_MOC_LITERAL(18, 192, 15), // "onRecorderError"
QT_MOC_LITERAL(19, 208, 21), // "QMediaRecorder::Error"
QT_MOC_LITERAL(20, 230, 5), // "error"
QT_MOC_LITERAL(21, 236, 23), // "onRecorderStatusChanged"
QT_MOC_LITERAL(22, 260, 22), // "QMediaRecorder::Status"
QT_MOC_LITERAL(23, 283, 6), // "status"
QT_MOC_LITERAL(24, 290, 22), // "onRecorderStateChanged"
QT_MOC_LITERAL(25, 313, 21), // "QMediaRecorder::State"
QT_MOC_LITERAL(26, 335, 5), // "state"
QT_MOC_LITERAL(27, 341, 11), // "finalizeNow"
QT_MOC_LITERAL(28, 353, 9), // "stateText"
QT_MOC_LITERAL(29, 363, 6), // "active"
QT_MOC_LITERAL(30, 370, 9), // "elapsedMs"
QT_MOC_LITERAL(31, 380, 11), // "elapsedText"
QT_MOC_LITERAL(32, 392, 10), // "recordings"
QT_MOC_LITERAL(33, 403, 11), // "storagePath"
QT_MOC_LITERAL(34, 415, 9) // "lastError"

    },
    "Recorder\0stateChanged\0\0elapsedChanged\0"
    "recordingsChanged\0lastErrorChanged\0"
    "errorOccurred\0message\0recordingSaved\0"
    "filePath\0start\0pause\0resume\0stop\0"
    "refresh\0clearError\0removeRecording\0"
    "updateElapsed\0onRecorderError\0"
    "QMediaRecorder::Error\0error\0"
    "onRecorderStatusChanged\0QMediaRecorder::Status\0"
    "status\0onRecorderStateChanged\0"
    "QMediaRecorder::State\0state\0finalizeNow\0"
    "stateText\0active\0elapsedMs\0elapsedText\0"
    "recordings\0storagePath\0lastError"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Recorder[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      18,   14, // methods
       8,  134, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  104,    2, 0x06 /* Public */,
       3,    0,  105,    2, 0x06 /* Public */,
       4,    0,  106,    2, 0x06 /* Public */,
       5,    0,  107,    2, 0x06 /* Public */,
       6,    1,  108,    2, 0x06 /* Public */,
       8,    1,  111,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      10,    0,  114,    2, 0x0a /* Public */,
      11,    0,  115,    2, 0x0a /* Public */,
      12,    0,  116,    2, 0x0a /* Public */,
      13,    0,  117,    2, 0x0a /* Public */,
      14,    0,  118,    2, 0x0a /* Public */,
      15,    0,  119,    2, 0x0a /* Public */,
      16,    1,  120,    2, 0x0a /* Public */,
      17,    0,  123,    2, 0x08 /* Private */,
      18,    1,  124,    2, 0x08 /* Private */,
      21,    1,  127,    2, 0x08 /* Private */,
      24,    1,  130,    2, 0x08 /* Private */,
      27,    0,  133,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void, QMetaType::QString,    9,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Bool, QMetaType::QString,    9,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 19,   20,
    QMetaType::Void, 0x80000000 | 22,   23,
    QMetaType::Void, 0x80000000 | 25,   26,
    QMetaType::Void,

 // properties: name, type, flags
      26, QMetaType::QString, 0x00495001,
      28, QMetaType::QString, 0x00495001,
      29, QMetaType::Bool, 0x00495001,
      30, QMetaType::LongLong, 0x00495001,
      31, QMetaType::QString, 0x00495001,
      32, QMetaType::QVariantList, 0x00495001,
      33, QMetaType::QString, 0x00095401,
      34, QMetaType::QString, 0x00495001,

 // properties: notify_signal_id
       0,
       0,
       0,
       1,
       1,
       2,
       0,
       3,

       0        // eod
};

void Recorder::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Recorder *_t = static_cast<Recorder *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->stateChanged(); break;
        case 1: _t->elapsedChanged(); break;
        case 2: _t->recordingsChanged(); break;
        case 3: _t->lastErrorChanged(); break;
        case 4: _t->errorOccurred((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 5: _t->recordingSaved((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 6: _t->start(); break;
        case 7: _t->pause(); break;
        case 8: _t->resume(); break;
        case 9: _t->stop(); break;
        case 10: _t->refresh(); break;
        case 11: _t->clearError(); break;
        case 12: { bool _r = _t->removeRecording((*reinterpret_cast< const QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 13: _t->updateElapsed(); break;
        case 14: _t->onRecorderError((*reinterpret_cast< QMediaRecorder::Error(*)>(_a[1]))); break;
        case 15: _t->onRecorderStatusChanged((*reinterpret_cast< QMediaRecorder::Status(*)>(_a[1]))); break;
        case 16: _t->onRecorderStateChanged((*reinterpret_cast< QMediaRecorder::State(*)>(_a[1]))); break;
        case 17: _t->finalizeNow(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 14:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QMediaRecorder::Error >(); break;
            }
            break;
        case 15:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QMediaRecorder::Status >(); break;
            }
            break;
        case 16:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QMediaRecorder::State >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (Recorder::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Recorder::stateChanged)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (Recorder::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Recorder::elapsedChanged)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (Recorder::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Recorder::recordingsChanged)) {
                *result = 2;
                return;
            }
        }
        {
            typedef void (Recorder::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Recorder::lastErrorChanged)) {
                *result = 3;
                return;
            }
        }
        {
            typedef void (Recorder::*_t)(const QString & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Recorder::errorOccurred)) {
                *result = 4;
                return;
            }
        }
        {
            typedef void (Recorder::*_t)(const QString & );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Recorder::recordingSaved)) {
                *result = 5;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        Recorder *_t = static_cast<Recorder *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->state(); break;
        case 1: *reinterpret_cast< QString*>(_v) = _t->stateText(); break;
        case 2: *reinterpret_cast< bool*>(_v) = _t->active(); break;
        case 3: *reinterpret_cast< qint64*>(_v) = _t->elapsedMs(); break;
        case 4: *reinterpret_cast< QString*>(_v) = _t->elapsedText(); break;
        case 5: *reinterpret_cast< QVariantList*>(_v) = _t->recordings(); break;
        case 6: *reinterpret_cast< QString*>(_v) = _t->storagePath(); break;
        case 7: *reinterpret_cast< QString*>(_v) = _t->lastError(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

const QMetaObject Recorder::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_Recorder.data,
      qt_meta_data_Recorder,  qt_static_metacall, Q_NULLPTR, Q_NULLPTR}
};


const QMetaObject *Recorder::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Recorder::qt_metacast(const char *_clname)
{
    if (!_clname) return Q_NULLPTR;
    if (!strcmp(_clname, qt_meta_stringdata_Recorder.stringdata0))
        return static_cast<void*>(const_cast< Recorder*>(this));
    return QObject::qt_metacast(_clname);
}

int Recorder::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    }
#ifndef QT_NO_PROPERTIES
   else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 8;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void Recorder::stateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, Q_NULLPTR);
}

// SIGNAL 1
void Recorder::elapsedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, Q_NULLPTR);
}

// SIGNAL 2
void Recorder::recordingsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, Q_NULLPTR);
}

// SIGNAL 3
void Recorder::lastErrorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, Q_NULLPTR);
}

// SIGNAL 4
void Recorder::errorOccurred(const QString & _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void Recorder::recordingSaved(const QString & _t1)
{
    void *_a[] = { Q_NULLPTR, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
QT_END_MOC_NAMESPACE
