#!/bin/env bash

QT_BUILD=$1
SRC_DIR=$(pwd)
BUILD_DIR="$SRC_DIR/build"
CMAKE_OPTS=(
    -B $BUILD_DIR
    -S $SRC_DIR
    -DBUILD_TESTING=OFF
    -DCMAKE_BUILD_TYPE=Release # nothing is optimized without it
    -Wno-dev
    -DKDE_INSTALL_USE_QT_SYS_PATHS=ON
)
PROJECT="darkly-rim"
_PROJECT="Darkly-rim"

build_qt6() {
    echo " *** Building with QT6 *** "
    remove_build
    remove_qt6_files
    cmake "${CMAKE_OPTS[@]}" -DBUILD_QT6=ON -DBUILD_QT5=OFF && cmake --build $BUILD_DIR -j $(nproc) && cd $BUILD_DIR && sudo cmake --install . && echo "Installation completed!" || echo "Installation failed!" && exit 1
    cd "$SRC_DIR"
}

build_qt5() {
    echo " *** Building with QT5 *** "
    remove_build
    remove_qt5_files
    cmake "${CMAKE_OPTS[@]}" -DBUILD_QT6=OFF -DBUILD_QT5=ON && cmake --build $BUILD_DIR -j $(nproc) && cd $BUILD_DIR && sudo cmake --install . && echo "Installation completed!" || echo "Installation failed!" && exit 1
    cd "$SRC_DIR"
}

# build using QT5 and QT6
build_default() {
    echo " *** Building with QT5 && QT6 *** "
    remove_build
    remove_qt5_files
    remove_qt6_files
    cmake "${CMAKE_OPTS[@]}" && cmake --build $BUILD_DIR -j $(nproc) && cd $BUILD_DIR && sudo cmake --install . && echo "Installation completed!" || echo "Installation failed!" && exit 1
    cd "$SRC_DIR"
}

remove_build() {
    if [ -d "$SRC_DIR/build" ]; then
        echo "Removing existing build directory"
        sudo rm -rf $SRC_DIR/build
    fi

    cd "$SRC_DIR"
}

# Remove only Darkly-rim Qt6 files (preserves upstream Darkly if installed)
remove_qt6_files() {
    files=(
        "/usr/lib64/qt6/plugins/styles/${PROJECT}6.so*"
        "/usr/lib/qt6/plugins/styles/${PROJECT}6.so*"
        "/usr/lib/x86_64-linux-gnu/qt6/plugins/styles/${PROJECT}6.so*"
        "/usr/share/kstyle/themes/${PROJECT}.themerc"
        "/usr/lib64/qt6/plugins/kstyle_config/darklyrimstyleconfig.so*"
        "/usr/lib/qt6/plugins/kstyle_config/darklyrimstyleconfig.so*"
        "/usr/lib/x86_64-linux-gnu/qt6/plugins/kstyle_config/darklyrimstyleconfig.so*"
        "/usr/share/applications/darklyrimstyleconfig.desktop"
        "/usr/bin/${PROJECT}-settings6"
        "/usr/share/icons/hicolor/scalable/apps/${PROJECT}-settings.svgz"
        "/usr/lib64/qt6/plugins/org.kde.kdecoration3/org.kde.${PROJECT}.so*"
        "/usr/lib/qt6/plugins/org.kde.kdecoration3/org.kde.${PROJECT}.so*"
        "/usr/lib/x86_64-linux-gnu/qt6/plugins/org.kde.kdecoration3/org.kde.${PROJECT}.so*"
        "/usr/lib64/qt6/plugins/org.kde.kdecoration3.kcm/kcm_darklyrimdecoration.so*"
        "/usr/lib/qt6/plugins/org.kde.kdecoration3.kcm/kcm_darklyrimdecoration.so*"
        "/usr/lib/x86_64-linux-gnu/qt6/plugins/org.kde.kdecoration3.kcm/kcm_darklyrimdecoration.so*"
        "/usr/share/applications/kcm_darklyrimdecoration.desktop"
        "/usr/share/kservices6/darklyrimdecorationconfig.desktop"
        "/usr/lib64/cmake/DarklyRim"
        "/usr/lib/cmake/DarklyRim"
        "/usr/share/color-schemes/${_PROJECT}.colors"
        "/usr/share/plasma/desktoptheme/${PROJECT}"
        "/usr/lib64/qt6/qml/org/kde/darklyrim"
        "/usr/lib/qt6/qml/org/kde/darklyrim"
        "/usr/lib/x86_64-linux-gnu/qt6/qml/org/kde/darklyrim"
        "/usr/lib64/qt6/qml/org/kde/kirigami/styles/org.kde.darklyrim"
        "/usr/lib/qt6/qml/org/kde/kirigami/styles/org.kde.darklyrim"
        "/usr/lib/x86_64-linux-gnu/qt6/qml/org/kde/kirigami/styles/org.kde.darklyrim"
        "/usr/lib64/qt6/plugins/kf6/kirigami/platform/org.kde.darklyrim.so*"
        "/usr/lib/qt6/plugins/kf6/kirigami/platform/org.kde.darklyrim.so*"
        "/usr/lib/x86_64-linux-gnu/qt6/plugins/kf6/kirigami/platform/org.kde.darklyrim.so*"
        "/usr/lib64/qt6/plugins/${PROJECT}"
        "/usr/lib/qt6/plugins/${PROJECT}"
        "/usr/lib/x86_64-linux-gnu/qt6/plugins/${PROJECT}"
        "/usr/lib64/cmake/QQC2DarklyRimStyle"
        "/usr/lib/cmake/QQC2DarklyRimStyle"
        "/usr/lib/x86_64-linux-gnu/cmake/QQC2DarklyRimStyle"
    )

    for f in "${files[@]}"; do
        sudo rm -rf $f
    done
}

# Remove only Darkly-rim Qt5 files
remove_qt5_files() {
    files=(
        "/usr/lib64/qt5/plugins/styles/${PROJECT}5.so*"
        "/usr/lib/qt5/plugins/styles/${PROJECT}5.so*"
        "/usr/lib64/qt/plugins/styles/${PROJECT}5.so*"
        "/usr/lib/x86_64-linux-gnu/qt5/plugins/styles/${PROJECT}5.so*"
    )

    for f in "${files[@]}"; do
        sudo rm -rf $f
    done
}

case "$QT_BUILD" in
qt5 | QT5)
    build_qt5
    ;;
qt6 | QT6)
    build_qt6
    ;;
remove)
    remove_qt5_files
    remove_qt6_files
    ;;
*)
    build_default
    ;;
esac
