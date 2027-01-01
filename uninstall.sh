#!/bin/bash

test "$(whoami)" != "root" && echo "[ERROR]: This script needs sudo access to remove files." && exit 1

rm -f /usr/lib/qt5/plugins/styles/darkly-rim5.so*
rm -f /usr/lib64/qt5/plugins/styles/darkly-rim5.so*
rm -f /usr/share/color-schemes/Darkly-rim.colors
rm -f /usr/lib/qt6/plugins/styles/darkly-rim6.so*
rm -f /usr/lib64/qt6/plugins/styles/darkly-rim6.so*
rm -f /usr/share/kstyle/themes/darkly-rim.themerc
rm -f /usr/lib/qt6/plugins/kstyle_config/darklyrimstyleconfig.so*
rm -f /usr/lib64/qt6/plugins/kstyle_config/darklyrimstyleconfig.so*
rm -f /usr/share/applications/darklyrimstyleconfig.desktop
rm -f /usr/bin/darkly-rim-settings6
rm -f /usr/share/icons/hicolor/scalable/apps/darkly-rim-settings.svgz
rm -f /usr/lib/qt6/plugins/org.kde.kdecoration3/org.kde.darkly-rim.so*
rm -f /usr/lib64/qt6/plugins/org.kde.kdecoration3/org.kde.darkly-rim.so*
rm -f /usr/lib/qt6/plugins/kwin/effects/plugins/darklyRimFloatingTitlebar.so*
rm -f /usr/lib64/qt6/plugins/kwin/effects/plugins/darklyRimFloatingTitlebar.so*
rm -f /usr/share/kservices6/darklyrimdecorationconfig.desktop
rm -f /usr/lib/qt6/plugins/org.kde.kdecoration3.kcm/kcm_darklyrimdecoration.so*
rm -f /usr/lib64/qt6/plugins/org.kde.kdecoration3.kcm/kcm_darklyrimdecoration.so*
rm -f /usr/share/applications/kcm_darklyrimdecoration.desktop
rm -rf /usr/lib/cmake/DarklyRim
rm -rf /usr/lib64/cmake/DarklyRim
rm -rf /usr/share/plasma/desktoptheme/darkly-rim
rm -f /usr/share/locale/*/LC_MESSAGES/darkly_rim_style_config.mo
rm -f /usr/share/locale/*/LC_MESSAGES/darkly_rim_kwin_deco.mo

# style for Qt Quick Controls
for lib in /usr/lib /usr/lib64 /usr/lib/x86_64-linux-gnu; do
    rm -rf ${lib}/qt6/qml/org/kde/darklyrim
    rm -rf ${lib}/qt6/qml/org/kde/kirigami/styles/org.kde.darklyrim
    rm -rf ${lib}/qt6/plugins/kf6/kirigami/platform/org.kde.darklyrim.so*
    rm -rf ${lib}/qt6/plugins/darkly-rim
    rm -rf ${lib}/cmake/QQC2DarklyRimStyle
done
