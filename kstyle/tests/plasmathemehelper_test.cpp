#include <KConfig>
#include <KConfigGroup>

#include <QDir>
#include <QDomDocument>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QPainter>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>

#ifdef DARKLY_TEST_HAVE_QT_SVG
#include <QSvgRenderer>
#endif

#include "config/darklyplasmathemehelper.h"
#include "darklystyleconfigdata.h"

using namespace Darkly;

class PlasmaThemeHelperTest : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir m_tempDir;
    QString m_sourceDesktopThemeDir;

private Q_SLOTS:
    void initTestCase();
    void cleanupTestCase();

    void testConfigDefaults();
    void testTransformSvgOpacity();
    void testApplyAdaptiveOpacity();
    void testApplySameOpacityWhenAdaptiveDisabled();
    void testScopeTogglesAndCleanup();
    void testMetadataSymlinkAndDanglingCleanup();
    void testThemeIsolationAndKWinBlur();
    void testPlasmoidHeadingSvg();
};

void PlasmaThemeHelperTest::initTestCase()
{
    QVERIFY(m_tempDir.isValid());
    QStandardPaths::setTestModeEnabled(true);
    m_sourceDesktopThemeDir = QStringLiteral(DARKLY_SOURCE_DESKTOPTHEME_DIR);
    QVERIFY(QFile::exists(m_sourceDesktopThemeDir + QStringLiteral("/dialogs/background.svg")));
    QVERIFY(QFile::exists(m_sourceDesktopThemeDir + QStringLiteral("/widgets/panel-background.svg")));
    QVERIFY(QFile::exists(m_sourceDesktopThemeDir + QStringLiteral("/widgets/tooltip.svg")));
}

void PlasmaThemeHelperTest::cleanupTestCase()
{
    QStandardPaths::setTestModeEnabled(false);
}

void PlasmaThemeHelperTest::testConfigDefaults()
{
    StyleConfigData::self()->setDefaults();

    QCOMPARE(StyleConfigData::plasmaThemeTransparencyEnabled(), false);
    QCOMPARE(StyleConfigData::plasmaThemeNormalOpacity(), 68);
    QCOMPARE(StyleConfigData::plasmaThemeAdaptiveEnabled(), true);
    QCOMPARE(StyleConfigData::plasmaThemeMaximizedOpacity(), 86);
    QCOMPARE(StyleConfigData::plasmaThemeContrastEnabled(), true);
    QCOMPARE(StyleConfigData::plasmaThemeApplyToPanel(), true);
    QCOMPARE(StyleConfigData::plasmaThemeApplyToTooltips(), true);
}

void PlasmaThemeHelperTest::testTransformSvgOpacity()
{
    QFile f(m_sourceDesktopThemeDir + QStringLiteral("/dialogs/background.svg"));
    QVERIFY(f.open(QIODevice::ReadOnly));
    const QByteArray raw = f.readAll();

    const QByteArray out = PlasmaThemeHelper::transformSvg(raw, 65);
    QVERIFY(!out.isEmpty());

    QDomDocument doc;
    QVERIFY(doc.setContent(out));

    const QString xmlText = QString::fromUtf8(out);
    QVERIFY(xmlText.contains(QStringLiteral("opacity:0.65")));
    QVERIFY(xmlText.contains(QStringLiteral("mask-center")));
    QVERIFY(xmlText.contains(QStringLiteral("shadow-center")));
    QVERIFY(xmlText.contains(QStringLiteral("hint-tile-center")));

#ifdef DARKLY_TEST_HAVE_QT_SVG
    QSvgRenderer renderer(out);
    QVERIFY(renderer.isValid());
    QVERIFY(renderer.elementExists(QStringLiteral("center")));

    QImage img(32, 32, QImage::Format_ARGB32);
    img.fill(Qt::transparent);
    {
        QPainter p(&img);
        renderer.render(&p, QStringLiteral("center"), QRectF(0, 0, 32, 32));
    }

    const int centerAlpha = qAlpha(img.pixel(16, 16));
    QVERIFY2(qAbs(centerAlpha - qRound(0.65 * 255)) <= 2, qPrintable(QStringLiteral("Expected rendered alpha ~166, got %1").arg(centerAlpha)));
#endif
}

void PlasmaThemeHelperTest::testApplyAdaptiveOpacity()
{
    const QString userDir = m_tempDir.path() + QStringLiteral("/adaptive-theme");

    PlasmaThemeOptions opts;
    opts.enabled = true;
    opts.normalOpacity = 65;
    opts.adaptiveEnabled = true;
    opts.maximizedOpacity = 85;
    opts.contrastEnabled = true;
    opts.applyToPanel = true;
    opts.applyToTooltips = true;

    QVERIFY(PlasmaThemeHelper::applyThemeOverrides(opts, m_sourceDesktopThemeDir, userDir));

    // Check plasmarc
    const QString plasmarcPath = userDir + QStringLiteral("/plasmarc");
    QVERIFY(QFile::exists(plasmarcPath));
    KConfig plasmarc(plasmarcPath, KConfig::SimpleConfig);
    QCOMPARE(plasmarc.group(QStringLiteral("BlurBehindEffect")).readEntry(QStringLiteral("enabled"), false), true);
    QCOMPARE(plasmarc.group(QStringLiteral("AdaptiveTransparency")).readEntry(QStringLiteral("enabled"), false), true);
    QCOMPARE(plasmarc.group(QStringLiteral("ContrastEffect")).readEntry(QStringLiteral("enabled"), false), true);

    // Normal dialog: 0.65
    QFile normalDialog(userDir + QStringLiteral("/dialogs/background.svg"));
    QVERIFY(normalDialog.open(QIODevice::ReadOnly));
    const QString normalDialogText = QString::fromUtf8(normalDialog.readAll());
    QVERIFY(normalDialogText.contains(QStringLiteral("opacity:0.65")));

    // Maximized dialog (solid/): 0.85 (still keeps Gaussian blur behind)
    QFile solidDialog(userDir + QStringLiteral("/solid/dialogs/background.svg"));
    QVERIFY(solidDialog.open(QIODevice::ReadOnly));
    const QString solidDialogText = QString::fromUtf8(solidDialog.readAll());
    QVERIFY(solidDialogText.contains(QStringLiteral("opacity:0.85")));

    // Panel & Tooltip files exist
    QVERIFY(QFile::exists(userDir + QStringLiteral("/widgets/panel-background.svg")));
    QVERIFY(QFile::exists(userDir + QStringLiteral("/solid/widgets/panel-background.svg")));
    QVERIFY(QFile::exists(userDir + QStringLiteral("/widgets/tooltip.svg")));
}

void PlasmaThemeHelperTest::testApplySameOpacityWhenAdaptiveDisabled()
{
    const QString userDir = m_tempDir.path() + QStringLiteral("/non-adaptive-theme");

    PlasmaThemeOptions opts;
    opts.enabled = true;
    opts.normalOpacity = 55;
    opts.adaptiveEnabled = false;
    opts.maximizedOpacity = 95;
    opts.contrastEnabled = false;
    opts.applyToPanel = false;
    opts.applyToTooltips = false;

    QVERIFY(PlasmaThemeHelper::applyThemeOverrides(opts, m_sourceDesktopThemeDir, userDir));

    KConfig plasmarc(userDir + QStringLiteral("/plasmarc"), KConfig::SimpleConfig);
    QCOMPARE(plasmarc.group(QStringLiteral("BlurBehindEffect")).readEntry(QStringLiteral("enabled"), false), true);
    QCOMPARE(plasmarc.group(QStringLiteral("AdaptiveTransparency")).readEntry(QStringLiteral("enabled"), true), false);
    QCOMPARE(plasmarc.group(QStringLiteral("ContrastEffect")).readEntry(QStringLiteral("enabled"), true), false);

    // Both normal and solid dialogs should use normalOpacity (0.55)
    QFile normalDialog(userDir + QStringLiteral("/dialogs/background.svg"));
    QVERIFY(normalDialog.open(QIODevice::ReadOnly));
    QVERIFY(QString::fromUtf8(normalDialog.readAll()).contains(QStringLiteral("opacity:0.55")));

    QFile solidDialog(userDir + QStringLiteral("/solid/dialogs/background.svg"));
    QVERIFY(solidDialog.open(QIODevice::ReadOnly));
    QVERIFY(QString::fromUtf8(solidDialog.readAll()).contains(QStringLiteral("opacity:0.55")));
}

void PlasmaThemeHelperTest::testScopeTogglesAndCleanup()
{
    const QString userDir = m_tempDir.path() + QStringLiteral("/scope-theme");

    PlasmaThemeOptions opts;
    opts.enabled = true;
    opts.applyToPanel = true;
    opts.applyToTooltips = true;
    QVERIFY(PlasmaThemeHelper::applyThemeOverrides(opts, m_sourceDesktopThemeDir, userDir));
    QVERIFY(QFile::exists(userDir + QStringLiteral("/widgets/panel-background.svg")));
    QVERIFY(QFile::exists(userDir + QStringLiteral("/solid/widgets/panel-background.svg")));
    QVERIFY(QFile::exists(userDir + QStringLiteral("/widgets/tooltip.svg")));

    // Disable panel and tooltip overrides
    opts.applyToPanel = false;
    opts.applyToTooltips = false;
    QVERIFY(PlasmaThemeHelper::applyThemeOverrides(opts, m_sourceDesktopThemeDir, userDir));
    QVERIFY(!QFile::exists(userDir + QStringLiteral("/widgets/panel-background.svg")));
    QVERIFY(!QFile::exists(userDir + QStringLiteral("/solid/widgets/panel-background.svg")));
    QVERIFY(!QFile::exists(userDir + QStringLiteral("/widgets/tooltip.svg")));
    QVERIFY(QFile::exists(userDir + QStringLiteral("/dialogs/background.svg")));
    QVERIFY(QFile::exists(userDir + QStringLiteral("/solid/dialogs/background.svg")));

    // Disable transparency completely -> clean removal of overrides and empty directories
    opts.enabled = false;
    QVERIFY(PlasmaThemeHelper::applyThemeOverrides(opts, m_sourceDesktopThemeDir, userDir));
    QVERIFY(!QFile::exists(userDir + QStringLiteral("/plasmarc")));
    QVERIFY(!QFile::exists(userDir + QStringLiteral("/dialogs/background.svg")));
    QVERIFY(!QFile::exists(userDir + QStringLiteral("/solid/dialogs/background.svg")));
    QVERIFY(!QDir(userDir).exists());
}

void PlasmaThemeHelperTest::testMetadataSymlinkAndDanglingCleanup()
{
    // Build a synthetic system desktoptheme dir containing metadata.json + dialogs/background.svg
    const QString mockSystemDir = m_tempDir.path() + QStringLiteral("/mock-sys-darkly-rim");
    QVERIFY(QDir().mkpath(mockSystemDir + QStringLiteral("/dialogs")));
    QVERIFY(QFile::copy(m_sourceDesktopThemeDir + QStringLiteral("/dialogs/background.svg"), mockSystemDir + QStringLiteral("/dialogs/background.svg")));

    const QString sysMetaPath = mockSystemDir + QStringLiteral("/metadata.json");
    {
        QFile meta(sysMetaPath);
        QVERIFY(meta.open(QIODevice::WriteOnly | QIODevice::Truncate));
        meta.write(R"({"KPlugin":{"Id":"darkly-rim","Name":"Darkly-rim"}})");
    }

    const QString userDir = m_tempDir.path() + QStringLiteral("/mock-user-darkly-rim");
    PlasmaThemeOptions opts;
    opts.enabled = true;
    opts.applyToPanel = false;
    opts.applyToTooltips = false;

    // First apply creates metadata.json symlink pointing to system metadata.json
    QVERIFY(PlasmaThemeHelper::applyThemeOverrides(opts, mockSystemDir, userDir));
    const QString userMetaPath = userDir + QStringLiteral("/metadata.json");
    const QFileInfo metaInfo(userMetaPath);
    QVERIFY(QFile::exists(userMetaPath));
    QVERIFY(metaInfo.isSymLink());
    QCOMPARE(metaInfo.symLinkTarget(), QFileInfo(sysMetaPath).absoluteFilePath());

    // Re-applying is idempotent
    QVERIFY(PlasmaThemeHelper::applyThemeOverrides(opts, mockSystemDir, userDir));
    QVERIFY(QFileInfo(userMetaPath).isSymLink());
    QCOMPARE(QFileInfo(userMetaPath).symLinkTarget(), QFileInfo(sysMetaPath).absoluteFilePath());

    // Simulate system package uninstall (metadata.json symlink becomes dangling)
    QVERIFY(QFile::remove(sysMetaPath));
    QVERIFY(!QFile::exists(userMetaPath));
    QVERIFY(QFileInfo(userMetaPath).isSymLink());

    // Disabling overrides still removes the dangling symlink and cleans up userDir completely
    QVERIFY(PlasmaThemeHelper::clearThemeOverrides(userDir));
    QVERIFY(!QFileInfo(userMetaPath).isSymLink());
    QVERIFY(!QDir(userDir).exists());
}

void PlasmaThemeHelperTest::testThemeIsolationAndKWinBlur()
{
    const QString plasmarcOther = m_tempDir.path() + QStringLiteral("/plasmarc-other");
    {
        KConfig cfg(plasmarcOther, KConfig::SimpleConfig);
        cfg.group(QStringLiteral("Theme")).writeEntry(QStringLiteral("name"), QStringLiteral("darkly"));
        cfg.sync();
    }
    QVERIFY(!PlasmaThemeHelper::isActivePlasmaTheme(plasmarcOther));

    const QString plasmarcActive = m_tempDir.path() + QStringLiteral("/plasmarc-active");
    {
        KConfig cfg(plasmarcActive, KConfig::SimpleConfig);
        cfg.group(QStringLiteral("Theme")).writeEntry(QStringLiteral("name"), QStringLiteral("darkly-rim"));
        cfg.sync();
    }
    QVERIFY(PlasmaThemeHelper::isActivePlasmaTheme(plasmarcActive));

    // Test KWin blur strength read/write & clamping
    const QString kwinrcPath = m_tempDir.path() + QStringLiteral("/kwinrc-test");
    QCOMPARE(PlasmaThemeHelper::readKWinBlurStrength(kwinrcPath), 5);
    QVERIFY(PlasmaThemeHelper::applyKWinBlurStrength(11, kwinrcPath, false));
    QCOMPARE(PlasmaThemeHelper::readKWinBlurStrength(kwinrcPath), 11);
    QVERIFY(PlasmaThemeHelper::applyKWinBlurStrength(99, kwinrcPath, false));
    QCOMPARE(PlasmaThemeHelper::readKWinBlurStrength(kwinrcPath), 15);
    QVERIFY(PlasmaThemeHelper::applyKWinBlurStrength(0, kwinrcPath, false));
    QCOMPARE(PlasmaThemeHelper::readKWinBlurStrength(kwinrcPath), 1);
}

void PlasmaThemeHelperTest::testPlasmoidHeadingSvg()
{
    const QString headingPath = m_sourceDesktopThemeDir + QStringLiteral("/widgets/plasmoidheading.svg");
    QVERIFY(QFile::exists(headingPath));

    QFile file(headingPath);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QByteArray raw = file.readAll();

    QDomDocument doc;
    QVERIFY(doc.setContent(raw));

#ifdef DARKLY_TEST_HAVE_QT_SVG
    QSvgRenderer renderer(raw);
    QVERIFY(renderer.isValid());

    const QStringList requiredIds = {
        QStringLiteral("hint-stretch-borders"), QStringLiteral("hint-top-margin"),    QStringLiteral("hint-bottom-margin"), QStringLiteral("hint-left-margin"),
        QStringLiteral("hint-right-margin"),    QStringLiteral("header-topleft"),     QStringLiteral("header-top"),         QStringLiteral("header-topright"),
        QStringLiteral("header-left"),          QStringLiteral("header-center"),      QStringLiteral("header-right"),       QStringLiteral("header-bottomleft"),
        QStringLiteral("header-bottom"),        QStringLiteral("header-bottomright"), QStringLiteral("footer-topleft"),     QStringLiteral("footer-top"),
        QStringLiteral("footer-topright"),      QStringLiteral("footer-left"),        QStringLiteral("footer-center"),      QStringLiteral("footer-right"),
        QStringLiteral("footer-bottomleft"),    QStringLiteral("footer-bottom"),      QStringLiteral("footer-bottomright"),
    };
    for (const QString &id : requiredIds) {
        QVERIFY2(renderer.elementExists(id), qPrintable(QStringLiteral("Missing SVG element: ") + id));
    }

    // Verify header-top gradient renders bright ColorScheme-Text (#eff0f1), NOT fallback black
    QImage topImg(32, 6, QImage::Format_ARGB32);
    topImg.fill(Qt::transparent);
    {
        QPainter p(&topImg);
        renderer.render(&p, QStringLiteral("header-top"), QRectF(0, 0, 32, 6));
    }
    const QColor topPx = topImg.pixelColor(16, 0);
    QVERIFY2(topPx.alpha() > 10 && topPx.alpha() < 40, qPrintable(QStringLiteral("Unexpected top alpha: %1").arg(topPx.alpha())));
    QVERIFY2(topPx.red() > 200 && topPx.green() > 200 && topPx.blue() > 200,
             qPrintable(QStringLiteral("Header top gradient did not pick up ColorScheme-Text color: (%1,%2,%3,%4)")
                            .arg(topPx.red())
                            .arg(topPx.green())
                            .arg(topPx.blue())
                            .arg(topPx.alpha())));

    // Verify header-center fades top -> bottom smoothly
    QImage midImg(32, 32, QImage::Format_ARGB32);
    midImg.fill(Qt::transparent);
    {
        QPainter p(&midImg);
        renderer.render(&p, QStringLiteral("header-center"), QRectF(0, 0, 32, 32));
    }
    QVERIFY(midImg.pixelColor(16, 0).alpha() > midImg.pixelColor(16, 31).alpha());
    QVERIFY(midImg.pixelColor(16, 0).red() > 200);

    // Verify header-bottom has 2px recessed track at y=4..5 with crisp bright bottom rim at y=5
    QImage botImg(32, 6, QImage::Format_ARGB32);
    botImg.fill(Qt::transparent);
    {
        QPainter p(&botImg);
        renderer.render(&p, QStringLiteral("header-bottom"), QRectF(0, 0, 32, 6));
    }
    const QColor trackBottomPx = botImg.pixelColor(16, 5);
    QVERIFY2(trackBottomPx.alpha() >= 25 && trackBottomPx.alpha() <= 50,
             qPrintable(QStringLiteral("Unexpected track bottom alpha: %1").arg(trackBottomPx.alpha())));
    QVERIFY2(trackBottomPx.red() > 200, qPrintable(QStringLiteral("Track bottom pixel not bright: r=%1").arg(trackBottomPx.red())));
#endif
}

QTEST_MAIN(PlasmaThemeHelperTest)
#include "plasmathemehelper_test.moc"
