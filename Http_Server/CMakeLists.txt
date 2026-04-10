cmake_minimum_required(VERSION 3.16)
project(HttpServerByMyself LANGUAGES CXX)

include(qt.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

list(APPEND CMAKE_PREFIX_PATH "C:/tools/nlomann_json")
find_package(nlohmann_json REQUIRED)

find_package(Qt6 REQUIRED COMPONENTS Widgets)



find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR}
    COMPONENTS
        Core
        HttpServer
        Sql


)
qt_standard_project_setup()



set(PROJECT_SOURCES
    App.cpp
    Server.cpp
    Server.h

    controller/ControllerApi.hpp
    controller/LoginController.hpp
    controller/UserController.hpp


    dao/db.hpp
    dao/UserDao.cpp
    dao/UserDao.h

    base/ErrorCode.hpp
    base/Result.hpp

    entity/User.hpp
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

set_target_properties(${PROJECT_NAME}
    PROPERTIES
        WIN32_EXECUTABLE FALSE
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        Qt::Core
        Qt::Sql
        Qt::HttpServer
        nlohmann_json::nlohmann_json
        Qt6::Widgets
)
