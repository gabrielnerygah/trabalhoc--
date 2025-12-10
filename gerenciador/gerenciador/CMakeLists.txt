cmake_minimum_required(VERSION 3.16)

project(gerenciador VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Core Sql LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Core Sql LinguistTools)

set(TS_FILES
    gerenciador_pt_BR.ts
)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.ui
    Planta.cpp
    GerenciadorPlantas.cpp
    ${TS_FILES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(gerenciador
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        manejo.h
    )

    qt_create_translation(QM_FILES
        ${CMAKE_SOURCE_DIR}
        ${TS_FILES}
    )

else()
    if(ANDROID)
        add_library(gerenciador SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(gerenciador
            ${PROJECT_SOURCES}
        )
    endif()

    qt5_create_translation(QM_FILES
        ${CMAKE_SOURCE_DIR}
        ${TS_FILES}
    )
endif()

target_link_libraries(gerenciador PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Sql
)
