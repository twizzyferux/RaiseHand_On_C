/****************************************************************************
** Generated QML type registration code
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <QtQml/qqml.h>
#include <QtQml/qqmlmoduleregistration.h>

#include <CallService.hpp>
#include <GalleryService.hpp>
#include <GifView.hpp>
#include <VideoStage.hpp>


#if !defined(QT_STATIC)
#define Q_QMLTYPE_EXPORT Q_DECL_EXPORT
#else
#define Q_QMLTYPE_EXPORT
#endif
Q_QMLTYPE_EXPORT void qml_register_types_RaiseHand()
{
    qmlRegisterTypesAndRevisions<CallVideoItem>("RaiseHand", 1);
    qmlRegisterAnonymousType<QQuickItem, 254>("RaiseHand", 1);
    qmlRegisterTypesAndRevisions<GalleryPreview>("RaiseHand", 1);
    qmlRegisterTypesAndRevisions<GifView>("RaiseHand", 1);
    qmlRegisterTypesAndRevisions<VideoStage>("RaiseHand", 1);
    qmlRegisterModule("RaiseHand", 1, 0);
}

static const QQmlModuleRegistration registration("RaiseHand", qml_register_types_RaiseHand);
