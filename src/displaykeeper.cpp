// The request goes to repowerd (com.canonical.Unity.Screen on the system
// bus), which hands out a cookie per request. Where the service is missing,
// as in the desktop build, the call fails and the display behaves as usual.

#include "displaykeeper.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusReply>
#include <QDebug>

static QDBusMessage screenCall(const QString &method)
{
    return QDBusMessage::createMethodCall(QStringLiteral("com.canonical.Unity.Screen"),
                                          QStringLiteral("/com/canonical/Unity/Screen"),
                                          QStringLiteral("com.canonical.Unity.Screen"), method);
}

DisplayKeeper::~DisplayKeeper()
{
    setKeepOn(false);
}

void DisplayKeeper::setKeepOn(bool keepOn)
{
    if (keepOn == (m_cookie != kNoRequest))
        return;
    if (keepOn) {
        const QDBusReply<int> reply =
            QDBusConnection::systemBus().call(screenCall(QStringLiteral("keepDisplayOn")));
        if (reply.isValid())
            m_cookie = reply.value();
        else
            qDebug() << "DisplayKeeper: keepDisplayOn failed:" << reply.error().message();
    } else {
        QDBusMessage release = screenCall(QStringLiteral("removeDisplayOnRequest"));
        release << m_cookie;
        QDBusConnection::systemBus().call(release, QDBus::NoBlock);
        m_cookie = kNoRequest;
    }
}
