#pragma comment(linker, R"(/subsystem:"console")")

#include <winsock2.h>
#include <Windows.h>

#include <QApplication>
#include <QThread>
#include <QFile>

#include <MinHook.h>

#include "roco_window/roco_window.h"
#include "packet/send_proxy.h"
#include "utils/hook.hpp"


int main(int argc, char *argv[])
{
    if (!roco::initHook()) {
        return EXIT_FAILURE;
    }

    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
    QGuiApplication::setAttribute(Qt::AA_DontCreateNativeWidgetSiblings);

    QApplication qtApp(argc, argv);

    if (QFile qss(QStringLiteral(":/qss/roco.qss"));
        qss.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qtApp.setStyleSheet(qss.readAll());
    }

    if (!roco::enableHook()) {
        return EXIT_FAILURE;
    }

    roco::rocoWindow rocoApp;
    rocoApp.show();

    auto qtAppRet {qtApp.exec()};

    rocoApp.gameOver();
    roco::sendProxy::ref().gameOver();

    if (!roco::disableHook()) {
        return EXIT_FAILURE;
    }

    if (!roco::delHook()) {
        return EXIT_FAILURE;
    }

    return qtAppRet;
}
