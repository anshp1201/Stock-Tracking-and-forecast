
#pragma once

#include <QString>


class UserSession {
public:
    static QString username;
};
inline QString UserSession::username = "";
