#include "recv_proxy.h"


namespace roco {
recvProxy::recvProxy(QObject *parent)
    : QObject(parent)
{

}

auto recvProxy::ref() -> recvProxy & {
    static recvProxy instance {};

    return instance;
}


auto recvProxy::detourRecv(SOCKET s, char * buf, int len, int flags) -> int {
    

    return ref().originRecv()(s, buf, len, flags);
}


auto recvProxy::originRecv() const -> decltype(&detourRecv) {
    return this->originFunc.load();
}

auto recvProxy::setOriginRecv(decltype(&detourRecv) origin) -> void {
    this->originFunc.store(origin);
}

auto recvProxy::recvSocket() const -> SOCKET {
    return this->recvSock.load();
}

auto recvProxy::setRecvSocket(SOCKET s) -> void {
    this->recvSock.store(s);
}

} // namespace roco