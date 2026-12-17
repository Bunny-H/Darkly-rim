#ifndef darklyplasmathemehelper_h
#define darklyplasmathemehelper_h

#include <QByteArray>
#include <QString>

namespace Darkly
{

struct PlasmaThemeOptions {
    bool enabled = false;
    int normalOpacity = 68;
    bool adaptiveEnabled = true;
    int maximizedOpacity = 86;
    bool contrastEnabled = true;
    bool applyToPanel = true;
    bool applyToTooltips = true;
};

class PlasmaThemeHelper
{
public:
    static QString themeId();
    static QString userThemeDir();
    static QString findSystemThemeDir();

    //* Transform a Plasma 9-patch SVG template with the desired opacity (0..100)
    static QByteArray transformSvg(const QByteArray &svgContent, int opacityPercent);

    //* Generate user-level overrides inside userThemeDir from templates in systemThemeDir
    static bool applyThemeOverrides(const PlasmaThemeOptions &options, const QString &systemThemeDir, const QString &userThemeDir);

    //* Remove all Darkly-rim generated files inside userThemeDir
    static bool clearThemeOverrides(const QString &userThemeDir);

    //* Remove cached Plasma theme files for darkly-rim in cacheDir
    static void clearThemeCache(const QString &cacheDir = QString());

    //* Check whether the user's current Plasma desktop theme is darkly-rim
    static bool isActivePlasmaTheme(const QString &plasmarcPath = QString());

    //* Apply user-level overrides, invalidate cache, and live-reload Plasma ONLY if darkly-rim is active
    static bool applyAndReload(const PlasmaThemeOptions &options, bool reloadIfActive = true);

    //* Read / write global KWin blur effect strength (1..15) in kwinrc
    static int readKWinBlurStrength(const QString &kwinrcPath = QString());
    static bool applyKWinBlurStrength(int strength, const QString &kwinrcPath = QString(), bool notifyKWin = true);
};

} // namespace Darkly

#endif
