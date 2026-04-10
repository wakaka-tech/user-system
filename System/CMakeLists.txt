cmake_minimum_required(VERSION 3.16)
project(System LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_PREFIX_PATH "C:/tools/nlomannh_json")
find_package(nlohmann_json REQUIRED)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR}
    COMPONENTS
        Core
        Gui
        Widgets
        NetWork
)
qt_standard_project_setup()

set(PROJECT_SOURCES
    main.cpp

    module/loginReg/LoginRegDlg.h
    module/loginReg/LoginRegDlg.cpp
    module/mainWindow/MainWindow.cpp
    module/mainWindow/MainWindow.ui
    module/mainWindow/MainWindow.h
    module/mainWindow/ControllerCenter.h
    module/mainWindow/ControllerCenter.cpp
    module/personal_center/Personal_center.cpp
    module/personal_center/Personal_center.ui
    module/personal_center/Personal_center.h
    module/userManagerPage/userManagerPage.h
    module/userManagerPage/userManagerPage.cpp
    module/userManagerPage/userManagerPage.ui
    module/userManagerPage/UserAddDlg.ui
    module/userManagerPage/UserAddDlg.h
    module/userManagerPage/UserAddDlg.cpp



    common/widgets/itemDelegate.cpp
    common/widgets/itemDelegate.h
    common/core/SEventFilterObject.h
    common/core/SEventFilterObject.cpp
    common/network/HttpMgr.cpp
    common/network/HttpMgr.h
    common/network/enums.hpp
    common/widgets/ClickLabel.cpp
    common/widgets/ClickLabel.h


    LoginRegDlg.rc
    Resource.qrc
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

set_target_properties(${PROJECT_NAME}
    PROPERTIES
        WIN32_EXECUTABLE FALSE
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt::Network
        nlohmann_json::nlohmann_json
)

