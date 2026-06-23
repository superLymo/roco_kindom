#pragma once

#include <WinSock2.h>

#include <atomic>

#include "qobject.h"
#include "qtmetamacros.h"
#include <QObject>

namespace roco {
class recvProxy : public QObject {
    Q_OBJECT

private:
    std::atomic<decltype(&recv)> originFunc {};
    std::atomic<SOCKET> recvSock {};

private:
    explicit recvProxy(QObject * parent = nullptr);
    
public:
    recvProxy(recvProxy const &) = delete;
    auto operator=(recvProxy const &) = delete;

    static auto ref() -> recvProxy &;

    static auto detourRecv(SOCKET s, char * buf, int len, int flags) -> int;

    auto originRecv() const -> decltype(&detourRecv);
    auto setOriginRecv(decltype(&detourRecv) origin) -> void;

    auto recvSocket() const -> SOCKET;
    auto setRecvSocket(SOCKET s) -> void;
};
}