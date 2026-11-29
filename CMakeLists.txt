cmake_minimum_required(VERSION 3.16)

project(WinTimer VERSION 1.1.0 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        winsleeptimer.h
        winsleeptimer.cpp
        settingsmanager.h
        settingsmanager.cpp
        i18n.h
        i18n.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(WinTimer
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        resources.qrc
        WinTimer.rc
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET WinTimer APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(WinTimer SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(WinTimer
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(WinTimer PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.WinTimer)
endif()
set_target_properties(WinTimer PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS WinTimer
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# UI translations (source strings are Ukrainian). Update the .ts files with lupdate, then fill in
# the translations; the .qm files are built and embedded under :/i18n automatically.
qt_add_translations(WinTimer
    TS_FILES translations/wintimer_en.ts translations/wintimer_fr.ts
    RESOURCE_PREFIX /i18n
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(WinTimer)
endif()

# Files that are part of the project but not built: listed only so that IDEs (Qt Creator) show them.
add_custom_target(WinTimerOtherFiles SOURCES
    .gitignore
    CLAUDE.md
    README.md
    README.en.md
    README.fr.md
    BUILD.md
    BUILD.en.md
    BUILD.fr.md
    LICENSE
    wintimer.iss
    tools/gen_third_party_notices.py
    licenses/lgpl-3.0.txt
    licenses/gpl-3.0.txt
    licenses/GCC-exception-3.1.txt
    licenses/winpthreads-COPYING.txt
    licenses/MIT.txt
    licenses/INSTALLER-LICENSE.txt
    licenses/INSTALLER-LICENSE.uk.txt
    licenses/INSTALLER-LICENSE.fr.txt
    licenses/THIRD-PARTY-NOTICES.txt
    timer.svg
    icons/check.svg
    flags/ua.svg
    flags/us.svg
    flags/fr.svg
)
