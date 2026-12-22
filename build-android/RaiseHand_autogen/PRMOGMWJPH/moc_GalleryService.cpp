/****************************************************************************
** Meta object code from reading C++ file 'GalleryService.hpp'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/core/GalleryService.hpp"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'GalleryService.hpp' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSGalleryServiceENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSGalleryServiceENDCLASS = QtMocHelpers::stringData(
    "GalleryService",
    "libraryChanged",
    "",
    "cameraChanged",
    "frameChanged",
    "shotReady",
    "url",
    "errorChanged",
    "text",
    "refresh",
    "startCamera",
    "stopCamera",
    "snap",
    "photos",
    "videos",
    "files",
    "cameraReady"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSGalleryServiceENDCLASS_t {
    uint offsetsAndSizes[34];
    char stringdata0[15];
    char stringdata1[15];
    char stringdata2[1];
    char stringdata3[14];
    char stringdata4[13];
    char stringdata5[10];
    char stringdata6[4];
    char stringdata7[13];
    char stringdata8[5];
    char stringdata9[8];
    char stringdata10[12];
    char stringdata11[11];
    char stringdata12[5];
    char stringdata13[7];
    char stringdata14[7];
    char stringdata15[6];
    char stringdata16[12];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSGalleryServiceENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSGalleryServiceENDCLASS_t qt_meta_stringdata_CLASSGalleryServiceENDCLASS = {
    {
        QT_MOC_LITERAL(0, 14),  // "GalleryService"
        QT_MOC_LITERAL(15, 14),  // "libraryChanged"
        QT_MOC_LITERAL(30, 0),  // ""
        QT_MOC_LITERAL(31, 13),  // "cameraChanged"
        QT_MOC_LITERAL(45, 12),  // "frameChanged"
        QT_MOC_LITERAL(58, 9),  // "shotReady"
        QT_MOC_LITERAL(68, 3),  // "url"
        QT_MOC_LITERAL(72, 12),  // "errorChanged"
        QT_MOC_LITERAL(85, 4),  // "text"
        QT_MOC_LITERAL(90, 7),  // "refresh"
        QT_MOC_LITERAL(98, 11),  // "startCamera"
        QT_MOC_LITERAL(110, 10),  // "stopCamera"
        QT_MOC_LITERAL(121, 4),  // "snap"
        QT_MOC_LITERAL(126, 6),  // "photos"
        QT_MOC_LITERAL(133, 6),  // "videos"
        QT_MOC_LITERAL(140, 5),  // "files"
        QT_MOC_LITERAL(146, 11)   // "cameraReady"
    },
    "GalleryService",
    "libraryChanged",
    "",
    "cameraChanged",
    "frameChanged",
    "shotReady",
    "url",
    "errorChanged",
    "text",
    "refresh",
    "startCamera",
    "stopCamera",
    "snap",
    "photos",
    "videos",
    "files",
    "cameraReady"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSGalleryServiceENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       4,   81, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   68,    2, 0x06,    5 /* Public */,
       3,    0,   69,    2, 0x06,    6 /* Public */,
       4,    0,   70,    2, 0x06,    7 /* Public */,
       5,    1,   71,    2, 0x06,    8 /* Public */,
       7,    1,   74,    2, 0x06,   10 /* Public */,

 // methods: name, argc, parameters, tag, flags, initial metatype offsets
       9,    0,   77,    2, 0x02,   12 /* Public */,
      10,    0,   78,    2, 0x02,   13 /* Public */,
      11,    0,   79,    2, 0x02,   14 /* Public */,
      12,    0,   80,    2, 0x02,   15 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    6,
    QMetaType::Void, QMetaType::QString,    8,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
      13, QMetaType::QStringList, 0x00015001, uint(0), 0,
      14, QMetaType::QStringList, 0x00015001, uint(0), 0,
      15, QMetaType::QStringList, 0x00015001, uint(0), 0,
      16, QMetaType::Bool, 0x00015001, uint(1), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject GalleryService::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_CLASSGalleryServiceENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSGalleryServiceENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSGalleryServiceENDCLASS_t,
        // property 'photos'
        QtPrivate::TypeAndForceComplete<QStringList, std::true_type>,
        // property 'videos'
        QtPrivate::TypeAndForceComplete<QStringList, std::true_type>,
        // property 'files'
        QtPrivate::TypeAndForceComplete<QStringList, std::true_type>,
        // property 'cameraReady'
        QtPrivate::TypeAndForceComplete<bool, std::true_type>,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<GalleryService, std::true_type>,
        // method 'libraryChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'cameraChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'frameChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'shotReady'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'errorChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'refresh'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'startCamera'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'stopCamera'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'snap'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void GalleryService::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<GalleryService *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->libraryChanged(); break;
        case 1: _t->cameraChanged(); break;
        case 2: _t->frameChanged(); break;
        case 3: _t->shotReady((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 4: _t->errorChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->refresh(); break;
        case 6: _t->startCamera(); break;
        case 7: _t->stopCamera(); break;
        case 8: _t->snap(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (GalleryService::*)();
            if (_t _q_method = &GalleryService::libraryChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (GalleryService::*)();
            if (_t _q_method = &GalleryService::cameraChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (GalleryService::*)();
            if (_t _q_method = &GalleryService::frameChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (GalleryService::*)(const QString & );
            if (_t _q_method = &GalleryService::shotReady; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (GalleryService::*)(const QString & );
            if (_t _q_method = &GalleryService::errorChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<GalleryService *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QStringList*>(_v) = _t->photos(); break;
        case 1: *reinterpret_cast< QStringList*>(_v) = _t->videos(); break;
        case 2: *reinterpret_cast< QStringList*>(_v) = _t->files(); break;
        case 3: *reinterpret_cast< bool*>(_v) = _t->cameraReady(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
}

const QMetaObject *GalleryService::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GalleryService::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSGalleryServiceENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int GalleryService::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    return _id;
}

// SIGNAL 0
void GalleryService::libraryChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void GalleryService::cameraChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void GalleryService::frameChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void GalleryService::shotReady(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void GalleryService::errorChanged(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSGalleryPreviewENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSGalleryPreviewENDCLASS = QtMocHelpers::stringData(
    "GalleryPreview",
    "QML.Element",
    "auto",
    "galleryChanged",
    "",
    "gallery"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSGalleryPreviewENDCLASS_t {
    uint offsetsAndSizes[12];
    char stringdata0[15];
    char stringdata1[12];
    char stringdata2[5];
    char stringdata3[15];
    char stringdata4[1];
    char stringdata5[8];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSGalleryPreviewENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSGalleryPreviewENDCLASS_t qt_meta_stringdata_CLASSGalleryPreviewENDCLASS = {
    {
        QT_MOC_LITERAL(0, 14),  // "GalleryPreview"
        QT_MOC_LITERAL(15, 11),  // "QML.Element"
        QT_MOC_LITERAL(27, 4),  // "auto"
        QT_MOC_LITERAL(32, 14),  // "galleryChanged"
        QT_MOC_LITERAL(47, 0),  // ""
        QT_MOC_LITERAL(48, 7)   // "gallery"
    },
    "GalleryPreview",
    "QML.Element",
    "auto",
    "galleryChanged",
    "",
    "gallery"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSGalleryPreviewENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       1,   14, // classinfo
       1,   16, // methods
       1,   23, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // classinfo: key, value
       1,    2,

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       3,    0,   22,    4, 0x06,    2 /* Public */,

 // signals: parameters
    QMetaType::Void,

 // properties: name, type, flags
       5, QMetaType::QObjectStar, 0x00015103, uint(0), 0,

       0        // eod
};

Q_CONSTINIT const QMetaObject GalleryPreview::staticMetaObject = { {
    QMetaObject::SuperData::link<QQuickPaintedItem::staticMetaObject>(),
    qt_meta_stringdata_CLASSGalleryPreviewENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSGalleryPreviewENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_metaTypeArray<
        // property 'gallery'
        QObject*,
        // Q_OBJECT / Q_GADGET
        GalleryPreview,
        // method 'galleryChanged'
        void
    >,
    nullptr
} };

void GalleryPreview::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<GalleryPreview *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->galleryChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (GalleryPreview::*)();
            if (_t _q_method = &GalleryPreview::galleryChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
    }else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<GalleryPreview *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QObject**>(_v) = _t->gallery(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<GalleryPreview *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setGallery(*reinterpret_cast< QObject**>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    } else if (_c == QMetaObject::BindableProperty) {
    }
    (void)_a;
}

const QMetaObject *GalleryPreview::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GalleryPreview::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSGalleryPreviewENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QQuickPaintedItem::qt_metacast(_clname);
}

int GalleryPreview::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QQuickPaintedItem::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 1;
    }else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    return _id;
}

// SIGNAL 0
void GalleryPreview::galleryChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
