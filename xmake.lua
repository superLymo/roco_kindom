add_rules("mode.debug", "mode.release")

set_languages("c++latest")

add_requires("minhook")

target("roco_launcher")
    add_rules("qt.widgetapp")

    add_includedirs("core/")
    
    add_files(
        "core/detour_function/*.cpp",
        "core/game_manager/*",
        "core/packet/*",
        "core/roco_window/*",
        "core/main.cpp"
    )
    
    add_files("ui/*.ui")
    
    add_files("res/roco.qrc")

    add_ldflags("/SUBSYSTEM:CONSOLE")
    add_cxflags("/utf-8")

    add_links("Qt6AxContainer", "Qt6AxBase")
    add_links("oleaut32")

    add_includedirs(
        "third_party/qwindowkit/include",
        "third_party/widgetframe/include",
        "third_party/concurrentqueue",
        "third_party/readerwriterqueue"
    )

    add_linkdirs(
        "third_party/qwindowkit/lib",
        "third_party/widgetframe/lib"
    )

    add_links(
        "QWKCore",
        "QWKWidgets",
        "WidgetFrame"
    )

    add_packages("minhook")