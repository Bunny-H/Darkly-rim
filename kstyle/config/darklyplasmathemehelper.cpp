#include "darklyplasmathemehelper.h"

#include <KConfig>
#include <KConfigGroup>

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDir>
#include <QDomDocument>
#include <QDomElement>
#include <QFile>
#include <QFileInfo>
#include <QSet>
#include <QStandardPaths>
#include <QThread>
#include <QtGlobal>

namespace Darkly
{

namespace
{

QString formatNumber(qreal value)
{
    QString s = QString::number(value, 'f', 4);
    while (s.contains(QLatin1Char('.')) && s.endsWith(QLatin1Char('0'))) {
        s.chop(1);
    }
    if (s.endsWith(QLatin1Char('.'))) {
        s.chop(1);
    }
    return s;
}

struct StyleEntry {
    QString key;
    QString value;
};

QList<StyleEntry> parseStyleAttribute(const QString &styleStr)
{
    QList<StyleEntry> entries;
    const QStringList parts = styleStr.split(QLatin1Char(';'), Qt::SkipEmptyParts);
    for (const QString &part : parts) {
        const int colon = part.indexOf(QLatin1Char(':'));
        if (colon <= 0) {
            continue;
        }
        const QString key = part.left(colon).trimmed().toLower();
        const QString value = part.mid(colon + 1).trimmed();
        bool replaced = false;
        for (StyleEntry &existing : entries) {
            if (existing.key == key) {
                existing.value = value;
                replaced = true;
                break;
            }
        }
        if (!replaced) {
            entries.append({key, value});
        }
    }
    return entries;
}

QString serializeStyleAttribute(const QList<StyleEntry> &entries)
{
    QStringList parts;
    parts.reserve(entries.size());
    for (const StyleEntry &entry : entries) {
        parts.append(entry.key + QLatin1Char(':') + entry.value);
    }
    return parts.join(QLatin1Char(';'));
}

QString getStyleValue(const QList<StyleEntry> &entries, const QString &key)
{
    for (const StyleEntry &entry : entries) {
        if (entry.key == key) {
            return entry.value;
        }
    }
    return QString();
}

void setStyleValue(QList<StyleEntry> &entries, const QString &key, const QString &value)
{
    for (StyleEntry &entry : entries) {
        if (entry.key == key) {
            entry.value = value;
            return;
        }
    }
    entries.append({key, value});
}

bool writeFileAtomically(const QString &targetPath, const QByteArray &data)
{
    const QFileInfo fi(targetPath);
    QDir dir;
    if (!dir.mkpath(fi.absolutePath())) {
        return false;
    }

    QFile file(targetPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    const qint64 written = file.write(data);
    file.close();
    return written == data.size();
}

bool transformAndWriteSvg(const QString &sourcePath, const QString &targetPath, int opacityPercent)
{
    QFile in(sourcePath);
    if (!in.open(QIODevice::ReadOnly)) {
        return false;
    }
    const QByteArray raw = in.readAll();
    in.close();

    const QByteArray transformed = PlasmaThemeHelper::transformSvg(raw, opacityPercent);
    if (transformed.isEmpty()) {
        return false;
    }
    return writeFileAtomically(targetPath, transformed);
}

void removeIfExists(const QString &path)
{
    const QFileInfo fi(path);
    if (fi.isSymLink() || QFile::exists(path)) {
        QFile::remove(path);
    }
}

bool syncMetadataJson(const QString &systemThemeDir, const QString &userThemeDir)
{
    const QString srcMeta = systemThemeDir + QStringLiteral("/metadata.json");
    if (!QFile::exists(srcMeta)) {
        return true;
    }

    const QString absSrcMeta = QFileInfo(srcMeta).absoluteFilePath();
    const QString dstMeta = userThemeDir + QStringLiteral("/metadata.json");
    const QFileInfo dstInfo(dstMeta);
    if (dstInfo.isSymLink() && dstInfo.symLinkTarget() == absSrcMeta) {
        return true;
    }

    removeIfExists(dstMeta);

    QDir dir;
    if (!dir.mkpath(userThemeDir)) {
        return false;
    }

    // Prefer a symlink so package upgrades stay in sync and uninstall leaves no ghost theme
    if (QFile::link(absSrcMeta, dstMeta)) {
        return true;
    }

    // Fallback to file copy on filesystems without symlink support
    return QFile::copy(absSrcMeta, dstMeta);
}

void removeDirIfEmpty(const QString &path)
{
    QDir dir(path);
    if (dir.exists() && dir.entryList(QDir::NoDotAndDotDot | QDir::AllEntries).isEmpty()) {
        QDir().rmdir(path);
    }
}

} // namespace

//__________________________________________________________________
QString PlasmaThemeHelper::themeId()
{
    return QStringLiteral("darkly-rim");
}

//__________________________________________________________________
QString PlasmaThemeHelper::userThemeDir()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/plasma/desktoptheme/") + themeId();
}

//__________________________________________________________________
QString PlasmaThemeHelper::findSystemThemeDir()
{
    const QString userDir = QDir::cleanPath(userThemeDir());
    const QStringList candidates =
        QStandardPaths::locateAll(QStandardPaths::GenericDataLocation, QStringLiteral("plasma/desktoptheme/") + themeId(), QStandardPaths::LocateDirectory);

    QString firstDialogOnlyDir;
    for (const QString &dir : candidates) {
        const QString cleaned = QDir::cleanPath(dir);
        if (cleaned == userDir) {
            continue;
        }
        if (QFile::exists(cleaned + QStringLiteral("/dialogs/background.svg"))) {
            if (QFile::exists(cleaned + QStringLiteral("/metadata.json"))) {
                return cleaned;
            }
            if (firstDialogOnlyDir.isEmpty()) {
                firstDialogOnlyDir = cleaned;
            }
        }
    }

    const QString fallback = QStringLiteral("/usr/share/plasma/desktoptheme/") + themeId();
    if (QFile::exists(fallback + QStringLiteral("/dialogs/background.svg")) && QFile::exists(fallback + QStringLiteral("/metadata.json"))) {
        return fallback;
    }

    if (!firstDialogOnlyDir.isEmpty()) {
        return firstDialogOnlyDir;
    }

    if (QFile::exists(fallback + QStringLiteral("/dialogs/background.svg"))) {
        return fallback;
    }

    return QString();
}

//__________________________________________________________________
QByteArray PlasmaThemeHelper::transformSvg(const QByteArray &svgContent, int opacityPercent)
{
    QDomDocument doc;
    if (!doc.setContent(svgContent)) {
        return QByteArray();
    }

    QDomElement root = doc.documentElement();
    if (root.isNull() || root.tagName() != QLatin1String("svg")) {
        return QByteArray();
    }

    const int clampedOpacity = qBound(0, opacityPercent, 100);
    const qreal alpha = clampedOpacity / 100.0;
    const QString alphaStr = formatNumber(alpha);

    static const QSet<QString> patchGroups = {
        QStringLiteral("top"),
        QStringLiteral("bottom"),
        QStringLiteral("left"),
        QStringLiteral("right"),
        QStringLiteral("center"),
        QStringLiteral("topleft"),
        QStringLiteral("topright"),
        QStringLiteral("bottomleft"),
        QStringLiteral("bottomright"),
    };

    for (QDomElement node = root.firstChildElement(); !node.isNull(); node = node.nextSiblingElement()) {
        const QString id = node.attribute(QStringLiteral("id"));

        // Handle top-level thick-center element used by panel-background.svg / tooltip.svg
        if (id == QLatin1String("thick-center") && node.tagName() == QLatin1String("rect")) {
            QList<StyleEntry> style = parseStyleAttribute(node.attribute(QStringLiteral("style")));
            setStyleValue(style, QStringLiteral("opacity"), alphaStr);
            setStyleValue(style, QStringLiteral("fill-opacity"), QStringLiteral("1"));
            node.setAttribute(QStringLiteral("style"), serializeStyleAttribute(style));
            continue;
        }

        if (node.tagName() != QLatin1String("g") || !patchGroups.contains(id)) {
            continue;
        }

        for (QDomElement child = node.firstChildElement(); !child.isNull(); child = child.nextSiblingElement()) {
            if (child.tagName() != QLatin1String("rect") && child.tagName() != QLatin1String("path")) {
                continue;
            }

            QList<StyleEntry> style = parseStyleAttribute(child.attribute(QStringLiteral("style")));
            const QString styleFill = getStyleValue(style, QStringLiteral("fill")).toLower();
            const QString attrFill = child.attribute(QStringLiteral("fill")).toLower();
            const QString effectiveFill = !styleFill.isEmpty() ? styleFill : attrFill;

            bool okOpacity = false;
            const QString opacityVal = getStyleValue(style, QStringLiteral("opacity"));
            const qreal origOpacity = opacityVal.isEmpty() ? 1.0 : opacityVal.toDouble(&okOpacity);
            const qreal parsedOpacity = (opacityVal.isEmpty() || okOpacity) ? origOpacity : 1.0;

            const bool isBackgroundClass = child.attribute(QStringLiteral("class")).contains(QLatin1String("ColorScheme-Background"));

            if (isBackgroundClass && effectiveFill == QLatin1String("currentcolor")) {
                if (parsedOpacity >= 0.99) {
                    // Main 9-patch background fill
                    setStyleValue(style, QStringLiteral("opacity"), alphaStr);
                    child.setAttribute(QStringLiteral("style"), serializeStyleAttribute(style));
                } else {
                    // 1px border strip (bottom/left/right): scale gently with background alpha to avoid opaque seams
                    const qreal scaledBorder = qBound(0.0, parsedOpacity * alpha * 0.45, 1.0);
                    setStyleValue(style, QStringLiteral("opacity"), formatNumber(scaledBorder));
                    child.setAttribute(QStringLiteral("style"), serializeStyleAttribute(style));
                }
            }
        }
    }

    return doc.toByteArray(2);
}

//__________________________________________________________________
bool PlasmaThemeHelper::applyThemeOverrides(const PlasmaThemeOptions &options, const QString &systemThemeDir, const QString &userThemeDir)
{
    if (!options.enabled) {
        return clearThemeOverrides(userThemeDir);
    }

    if (systemThemeDir.isEmpty() || userThemeDir.isEmpty()) {
        return false;
    }

    const QString dialogSrc = systemThemeDir + QStringLiteral("/dialogs/background.svg");
    if (!QFile::exists(dialogSrc)) {
        return false;
    }

    const int normalOpacity = qBound(0, options.normalOpacity, 100);
    const int maxOpacity = options.adaptiveEnabled ? qBound(0, options.maximizedOpacity, 100) : normalOpacity;
    const bool adaptiveDistinct = options.adaptiveEnabled && (maxOpacity != normalOpacity);

    // 0. Ensure metadata.json is present in userThemeDir so KF6 KSvg::ImageSet and Plasma::Theme
    //    accept the user-directory override instead of rejecting darkly-rim and falling back to Breeze
    if (!syncMetadataJson(systemThemeDir, userThemeDir)) {
        return false;
    }

    // 1. Write user-scoped plasmarc (only inside darkly-rim theme directory)
    QString plasmarcContent;
    plasmarcContent += QStringLiteral("[BlurBehindEffect]\n");
    plasmarcContent += QStringLiteral("enabled=true\n\n");
    plasmarcContent += QStringLiteral("[Settings]\n");
    plasmarcContent += QStringLiteral("FallbackTheme=breeze\n\n");
    plasmarcContent += QStringLiteral("[AdaptiveTransparency]\n");
    plasmarcContent += QStringLiteral("enabled=%1\n\n").arg(adaptiveDistinct ? QStringLiteral("true") : QStringLiteral("false"));
    plasmarcContent += QStringLiteral("[ContrastEffect]\n");
    if (options.contrastEnabled) {
        plasmarcContent += QStringLiteral("enabled=true\n");
        plasmarcContent += QStringLiteral("contrast=0.85\n");
        plasmarcContent += QStringLiteral("intensity=0.82\n");
        plasmarcContent += QStringLiteral("saturation=1.45\n");
    } else {
        plasmarcContent += QStringLiteral("enabled=false\n");
    }

    if (!writeFileAtomically(userThemeDir + QStringLiteral("/plasmarc"), plasmarcContent.toUtf8())) {
        return false;
    }

    // 2. Dialogs (Start Menu, System Tray, Calendar, Notifications, all Plasma popups)
    if (!transformAndWriteSvg(dialogSrc, userThemeDir + QStringLiteral("/dialogs/background.svg"), normalOpacity)) {
        return false;
    }

    // Always write solid/dialogs/background.svg when enabled so KSvg never falls back to Breeze's solid/
    if (!transformAndWriteSvg(dialogSrc, userThemeDir + QStringLiteral("/solid/dialogs/background.svg"), maxOpacity)) {
        return false;
    }

    // 3. Panel background (optional)
    const QString panelSrc = systemThemeDir + QStringLiteral("/widgets/panel-background.svg");
    if (options.applyToPanel && QFile::exists(panelSrc)) {
        if (!transformAndWriteSvg(panelSrc, userThemeDir + QStringLiteral("/widgets/panel-background.svg"), normalOpacity)) {
            return false;
        }
        if (!transformAndWriteSvg(panelSrc, userThemeDir + QStringLiteral("/solid/widgets/panel-background.svg"), maxOpacity)) {
            return false;
        }
    } else {
        removeIfExists(userThemeDir + QStringLiteral("/widgets/panel-background.svg"));
        removeIfExists(userThemeDir + QStringLiteral("/solid/widgets/panel-background.svg"));
        removeDirIfEmpty(userThemeDir + QStringLiteral("/solid/widgets"));
    }

    // 4. Tooltips (optional)
    const QString tooltipSrc = systemThemeDir + QStringLiteral("/widgets/tooltip.svg");
    if (options.applyToTooltips && QFile::exists(tooltipSrc)) {
        if (!transformAndWriteSvg(tooltipSrc, userThemeDir + QStringLiteral("/widgets/tooltip.svg"), normalOpacity)) {
            return false;
        }
    } else {
        removeIfExists(userThemeDir + QStringLiteral("/widgets/tooltip.svg"));
    }

    removeDirIfEmpty(userThemeDir + QStringLiteral("/widgets"));
    return true;
}

//__________________________________________________________________
bool PlasmaThemeHelper::clearThemeOverrides(const QString &userThemeDir)
{
    if (userThemeDir.isEmpty()) {
        return false;
    }

    removeIfExists(userThemeDir + QStringLiteral("/metadata.json"));
    removeIfExists(userThemeDir + QStringLiteral("/plasmarc"));
    removeIfExists(userThemeDir + QStringLiteral("/dialogs/background.svg"));
    removeIfExists(userThemeDir + QStringLiteral("/solid/dialogs/background.svg"));
    removeIfExists(userThemeDir + QStringLiteral("/widgets/panel-background.svg"));
    removeIfExists(userThemeDir + QStringLiteral("/solid/widgets/panel-background.svg"));
    removeIfExists(userThemeDir + QStringLiteral("/widgets/tooltip.svg"));

    removeDirIfEmpty(userThemeDir + QStringLiteral("/solid/dialogs"));
    removeDirIfEmpty(userThemeDir + QStringLiteral("/solid/widgets"));
    removeDirIfEmpty(userThemeDir + QStringLiteral("/solid"));
    removeDirIfEmpty(userThemeDir + QStringLiteral("/dialogs"));
    removeDirIfEmpty(userThemeDir + QStringLiteral("/widgets"));
    removeDirIfEmpty(userThemeDir);

    return true;
}

//__________________________________________________________________
void PlasmaThemeHelper::clearThemeCache(const QString &cacheDir)
{
    const QString dirPath = cacheDir.isEmpty() ? QStandardPaths::writableLocation(QStandardPaths::GenericCacheLocation) : cacheDir;

    if (dirPath.isEmpty()) {
        return;
    }

    QDir dir(dirPath);
    if (!dir.exists()) {
        return;
    }

    const QStringList filters = {
        QStringLiteral("plasma_theme_") + themeId() + QStringLiteral("*"),
        QStringLiteral("plasma-svgelements-") + themeId() + QStringLiteral("*"),
    };
    const QStringList files = dir.entryList(filters, QDir::Files);
    for (const QString &file : files) {
        dir.remove(file);
    }
}

//__________________________________________________________________
bool PlasmaThemeHelper::isActivePlasmaTheme(const QString &plasmarcPath)
{
    KConfig config(plasmarcPath.isEmpty() ? QStringLiteral("plasmarc") : plasmarcPath, KConfig::SimpleConfig);
    const KConfigGroup themeGroup = config.group(QStringLiteral("Theme"));
    return themeGroup.readEntry(QStringLiteral("name"), QString()) == themeId();
}

//__________________________________________________________________
bool PlasmaThemeHelper::applyAndReload(const PlasmaThemeOptions &options, bool reloadIfActive)
{
    const QString systemDir = findSystemThemeDir();
    const QString userDir = userThemeDir();

    const bool ok = options.enabled ? applyThemeOverrides(options, systemDir, userDir) : clearThemeOverrides(userDir);

    // Strictly only trigger Plasma theme reload when darkly-rim is currently active.
    // Never touch plasmarc or switch themes if the user is using Breeze, upstream Darkly, or another theme.
    if (ok && reloadIfActive && isActivePlasmaTheme()) {
        KConfig plasmarc(QStringLiteral("plasmarc"));
        KConfigGroup themeGroup(&plasmarc, QStringLiteral("Theme"));
        if (themeGroup.readEntry(QStringLiteral("name"), QString()) == themeId()) {
            themeGroup.writeEntry(QStringLiteral("name"), QStringLiteral("default"), KConfig::Notify);
            plasmarc.sync();
            clearThemeCache();
            // Give plasmashell's KConfigWatcher enough time to process the D-Bus change and drop
            // its in-memory QPixmapCache for darkly-rim before switching back
            QThread::msleep(250);
            themeGroup.writeEntry(QStringLiteral("name"), themeId(), KConfig::Notify);
            plasmarc.sync();
            return ok;
        }
    }

    clearThemeCache();
    return ok;
}

//__________________________________________________________________
int PlasmaThemeHelper::readKWinBlurStrength(const QString &kwinrcPath)
{
    KConfig config(kwinrcPath.isEmpty() ? QStringLiteral("kwinrc") : kwinrcPath, KConfig::SimpleConfig);
    const KConfigGroup blurGroup = config.group(QStringLiteral("Effect-blur"));
    return qBound(1, blurGroup.readEntry(QStringLiteral("BlurStrength"), 5), 15);
}

//__________________________________________________________________
bool PlasmaThemeHelper::applyKWinBlurStrength(int strength, const QString &kwinrcPath, bool notifyKWin)
{
    const int clamped = qBound(1, strength, 15);
    KConfig config(kwinrcPath.isEmpty() ? QStringLiteral("kwinrc") : kwinrcPath, KConfig::SimpleConfig);
    KConfigGroup blurGroup = config.group(QStringLiteral("Effect-blur"));
    blurGroup.writeEntry(QStringLiteral("BlurStrength"), clamped);
    if (!config.sync()) {
        return false;
    }

    if (notifyKWin) {
        QDBusMessage msg = QDBusMessage::createMethodCall(QStringLiteral("org.kde.KWin"),
                                                          QStringLiteral("/Effects"),
                                                          QStringLiteral("org.kde.kwin.Effects"),
                                                          QStringLiteral("reconfigureEffect"));
        msg << QStringLiteral("blur");
        QDBusConnection::sessionBus().call(msg, QDBus::NoBlock);
    }

    return true;
}

} // namespace Darkly
