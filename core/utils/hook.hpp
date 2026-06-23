#pragma once

#include <winsock2.h>
#include <Windows.h>

#include <MinHook.h>

#include <QDebug>

#include <packet/send_proxy.h>
#include <packet/recv_proxy.h>

namespace roco {
    namespace hide__ {
        inline auto hookSend(HMODULE ws2Handle) -> bool {
            auto pTargetFunc {reinterpret_cast<decltype(&::send)>(GetProcAddress(ws2Handle, "send"))};

            if (!pTargetFunc) {
                qDebug() << "send func cannot be found!\n";

                return false;
            }

            decltype(pTargetFunc) pOriginalFunc {};

            if (MH_CreateHook(reinterpret_cast<LPVOID>(pTargetFunc),
                            reinterpret_cast<LPVOID>(&roco::sendProxy::detourSend),
                            reinterpret_cast<LPVOID*>(&pOriginalFunc)) != MH_OK) {
                qDebug() << __LINE__ << '\n';

                return false;
            }

            roco::sendProxy::ref().setSendFunc(pOriginalFunc);

            return true;
        }

        inline auto hookRecv(HMODULE ws2Handle) -> bool {
            auto pTargetFunc {reinterpret_cast<decltype(&::recv)>(GetProcAddress(ws2Handle, "recv"))};

            if (!pTargetFunc) {
                qDebug() << "recv func cannot be found!\n";

                return false;
            }

            decltype(pTargetFunc) pOriginalFunc {};

            if (MH_CreateHook(reinterpret_cast<LPVOID>(pTargetFunc),
                            reinterpret_cast<LPVOID>(&roco::recvProxy::detourRecv),
                            reinterpret_cast<LPVOID*>(&pOriginalFunc)) != MH_OK) {
                qDebug() << __LINE__ << '\n';

                return false;
            }

            roco::recvProxy::ref().setOriginRecv(pOriginalFunc);

            return true;
        }
    }

    inline auto initHook() -> bool {
        // WSADATA wsadt;

        // if (WSAStartup(MAKEWORD(2, 2), &wsadt) != NO_ERROR) {
        //     qDebug() << "wsa start up failed!\n";

        //     return EXIT_FAILURE;
        // }

        if (MH_Initialize() != MH_OK) {
            qDebug() << __LINE__ << '\n';

            return false;
        }

        auto ws2Handle {GetModuleHandleA("ws2_32")};

        if (!ws2Handle) {
            qDebug() << "wsw_32 module cannot be loaded!\n";

            return false;
        }

        return hide__::hookSend(ws2Handle) && hide__::hookRecv(ws2Handle);
    }

    inline auto delHook() -> bool {
        auto result {MH_Uninitialize() == MH_OK};

        // WSACleanup();
        
        return result;
    }

    inline auto enableHook() -> bool {
        return MH_EnableHook(MH_ALL_HOOKS) == MH_OK;
    }

    inline auto disableHook() -> bool {
        return MH_DisableHook(MH_ALL_HOOKS) == MH_OK;
    }
}