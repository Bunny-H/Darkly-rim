cmake_minimum_required(VERSION 3.16)

set(CPACK_PACKAGE_NAME "darkly-rim")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Personal fork of Darkly with hover-colored window outlines and customizable Plasma Gaussian blur")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/Bunny-H/Darkly-rim")
set(CPACK_OUTPUT_FILE_PREFIX "${PROJECT_SOURCE_DIR}/packages")
set(CPACK_VERBATIM_VARIABLES YES)

set(SourceIgnoreFiles 
    ".cache"
    ".clang-format"
    ".clangd"
    ".git/"
    ".gitea/"
    ".github/"
    ".gitignore"
    ".idea"
    "CMakeCache.txt"
    "CMakeFiles/"
    "CPackConfig.cmake$"
    "CPackSourceConfig.cmake"
    "CTestTestfile.cmake"
    "Makefile"
    "_CPack_Packages/"
    "build/"
    "cmake-build*"
    "cmake_install.cmake"
    "dist/"
    "packages/"
)

# Escape any '.' and '/' characters
string(REPLACE "." "\\\." SourceIgnoreFiles "${SourceIgnoreFiles}")
string(REPLACE "/" "\\\/" SourceIgnoreFiles "${SourceIgnoreFiles}")

# Override install prefix for package target
set(CMAKE_INSTALL_PREFIX ".")
string(REGEX REPLACE "^/(.*)" "\\1" 
    CPACK_PACKAGING_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}"
)

if(BUILD_RPMS)
    set(CPACK_SET_DESTDIR OFF)
    set(CMAKE_INSTALL_PREFIX "/usr")
    set(CPACK_PACKAGING_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")
    set(CPACK_RPM_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}.x86_64.rpm")
    set(CPACK_RPM_PACKAGE_LICENSE "GPL-2.0-or-later")
    set(CPACK_RPM_PACKAGE_AUTOREQPROV ON)
    # openSUSE adds a dependency for each import of a QML file, but this module only exists in the resources of the QQC2 style
    set(CPACK_RPM_SPEC_MORE_DEFINE "%define __requires_exclude org.kde.darklyrim.originals")
    set(CPACK_RPM_EXCLUDE_FROM_AUTO_FILELIST_ADDITION
        "/usr/lib64/cmake"
        "/usr/lib64/qt6"
        "/usr/lib64/qt6/plugins"
        "/usr/lib64/qt6/plugins/kf6"
        "/usr/lib64/qt6/plugins/kf6/kirigami"
        "/usr/lib64/qt6/plugins/kf6/kirigami/platform"
        "/usr/lib64/qt6/plugins/styles"
        "/usr/lib64/qt6/plugins/kstyle_config"
        "/usr/lib64/qt6/plugins/kwin"
        "/usr/lib64/qt6/plugins/kwin/effects"
        "/usr/lib64/qt6/plugins/kwin/effects/plugins"
        "/usr/lib64/qt6/plugins/org.kde.kdecoration3"
        "/usr/lib64/qt6/plugins/org.kde.kdecoration3.kcm"
        "/usr/lib64/qt6/qml"
        "/usr/lib64/qt6/qml/org"
        "/usr/lib64/qt6/qml/org/kde"
        "/usr/lib64/qt6/qml/org/kde/kirigami"
        "/usr/lib64/qt6/qml/org/kde/kirigami/styles"
        "/usr/share/applications"
        "/usr/share/color-schemes"
        "/usr/share/icons"
        "/usr/share/icons/hicolor"
        "/usr/share/icons/hicolor/scalable"
        "/usr/share/icons/hicolor/scalable/apps"
        "/usr/share/kservices6"
        "/usr/share/kstyle"
        "/usr/share/kstyle/themes"
        "/usr/share/locale"
        "/usr/share/plasma"
        "/usr/share/plasma/desktoptheme"
    )
endif()

if(BUILD_DEBS)
    set(CPACK_SET_DESTDIR OFF)
    set(CMAKE_INSTALL_PREFIX "/usr")
    set(CPACK_PACKAGING_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")
    set(CPACK_DEBIAN_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}_amd64.deb")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Bunny-H <https://github.com/Bunny-H/Darkly-rim>")
    set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "amd64")
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
endif()

include(CPack)

add_custom_target(spackages
    COMMAND "${CMAKE_COMMAND}"
        --build "${CMAKE_BINARY_DIR}"
        --target package_source
    VERBATIM
    USES_TERMINAL
)

# vim: ts=4:sw=4:sts=4:et:syntax=cmake
