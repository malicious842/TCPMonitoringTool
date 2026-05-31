cmake_minimum_required(VERSION 3.19)
project(TCPMonitoringTool LANGUAGES CXX)

#パッケージなければここに追加
find_package(Qt6 6.5 REQUIRED COMPONENTS
    Core
    Widgets
    Network
    SerialBus
    LinguistTools
)

qt_standard_project_setup()

#ファイルはここに追加
qt_add_executable(TCPMonitoringTool
    WIN32 MACOSX_BUNDLE
    main.cpp
    ui/mainwindow.cpp
    ui/mainwindow.h
    ui/mainwindow.ui
    Core/jsonloader.h Core/jsonloader.cpp
    Resources/config.json
    Core/tcpclient.h Core/tcpclient.cpp
    Core/modbusclient.h Core/modbusclient.cpp
    UI/connectionstatemanager.h UI/connectionstatemanager.cpp
)
#フォルダはここに追加
target_include_directories(TCPMonitoringTool PRIVATE
    Core
    ui
)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/Resources)

configure_file(
    ${CMAKE_SOURCE_DIR}/Resources/config.json
    ${CMAKE_BINARY_DIR}/Resources/config.json
    COPYONLY
)
#UIの文字を日本語/英語切り替えする仕組み
qt_add_translations(
    TARGETS TCPMonitoringTool
    TS_FILES TCPMonitoringTool_ja_JP.ts
)

target_link_libraries(TCPMonitoringTool
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network #追加
        Qt6::SerialBus  #追加
)

install(TARGETS TCPMonitoringTool
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET TCPMonitoringTool
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
