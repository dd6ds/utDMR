// Keeps the phone's display on while UTDMR is in the foreground. When the
// screen blanks, Lomiri suspends the app and the audio of the QSO stops.
#pragma once

#include <QObject>

class DisplayKeeper : public QObject
{
    Q_OBJECT
public:
    using QObject::QObject;
    ~DisplayKeeper() override;

    void setKeepOn(bool keepOn);

private:
    static constexpr int kNoRequest = -1;
    int m_cookie = kNoRequest;
};
