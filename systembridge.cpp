#include "systembridge.h"

#include "eventmonitor.h"

#include <QAction>
#include <QAudioOutput>
#include <QClipboard>
#include <QCursor>
#include <QGuiApplication>
#include <QIcon>
#include <QMediaPlayer>
#include <QMenu>
#include <QScreen>
#include <QSystemTrayIcon>
#include <QUrl>
#include <QUrlQuery>

SystemBridge::SystemBridge(QObject *parent)
    : QObject(parent),
      m_settings("deepin", "gxde-dict"),
      m_trayIcon(new QSystemTrayIcon(this)),
      m_trayMenu(new QMenu),
      m_player(new QMediaPlayer(this)),
      m_audioOutput(new QAudioOutput(this)),
      m_monitor(nullptr),
      m_wordingEnabled(m_settings.value("wording", false).toBool()),
      m_trayEnabled(m_settings.value("tray", false).toBool()),
      m_darkTheme(m_settings.value("darkTheme", false).toBool())
{
    if (!m_settings.contains("darkTheme")) {
        m_settings.setValue("darkTheme", m_darkTheme);
    }

    m_trayIcon->setIcon(QIcon(":/images/gxde-dict.svg"));
    m_trayIcon->setToolTip(tr("GXDE-Dictionary"));
    m_trayIcon->setContextMenu(m_trayMenu);
    QAction *openAction = m_trayMenu->addAction(tr("打开"));
    QAction *quitAction = m_trayMenu->addAction(tr("退出"));
    connect(openAction, &QAction::triggered, this, &SystemBridge::openRequested);
    connect(quitAction, &QAction::triggered, this, &SystemBridge::quitRequested);
    connect(m_trayIcon, &QSystemTrayIcon::activated, this,
            [this](QSystemTrayIcon::ActivationReason reason) {
                if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick) {
                    emit openRequested();
                }
            });
    if (m_trayEnabled) {
        m_trayIcon->show();
    }

    connect(QGuiApplication::clipboard(), &QClipboard::selectionChanged,
            this, &SystemBridge::onClipboardSelectionChanged);

    m_player->setAudioOutput(m_audioOutput);

    const QString lang = qEnvironmentVariable("LANG", "zh_CN.UTF-8");
    m_systemLanguage = lang.section('.', 0, 0).section('_', 0, 0);
    if (m_systemLanguage.isEmpty()) {
        m_systemLanguage = QStringLiteral("zh");
    }

    // PRIMARY selection and XRecord only exist on X11.
    if (QGuiApplication::platformName() == QStringLiteral("xcb")) {
        m_monitor = new EventMonitor(this);
        connect(m_monitor, &EventMonitor::buttonPress, this, [this](int x, int y) {
            QScreen *screen = QGuiApplication::primaryScreen();
            const qreal ratio = screen ? screen->devicePixelRatio() : 1.0;
            emit globalButtonPressed(qRound(x / ratio), qRound(y / ratio));
        });
        m_monitor->start();
    }
}

SystemBridge::~SystemBridge()
{
    delete m_trayMenu;
}

bool SystemBridge::wordingEnabled() const
{
    return m_wordingEnabled;
}

bool SystemBridge::trayEnabled() const
{
    return m_trayEnabled;
}

bool SystemBridge::darkTheme() const
{
    return m_darkTheme;
}

QString SystemBridge::systemLanguage() const
{
    return m_systemLanguage;
}

void SystemBridge::setWordingEnabled(bool enabled)
{
    if (m_wordingEnabled == enabled) {
        return;
    }
    m_wordingEnabled = enabled;
    m_settings.setValue("wording", enabled);
    emit wordingEnabledChanged(enabled);
}

void SystemBridge::setTrayEnabled(bool enabled)
{
    if (m_trayEnabled == enabled) {
        return;
    }
    m_trayEnabled = enabled;
    m_settings.setValue("tray", enabled);
    if (enabled) {
        m_trayIcon->show();
    } else {
        m_trayIcon->hide();
    }
    emit trayEnabledChanged(enabled);
}

void SystemBridge::setDarkTheme(bool enabled)
{
    if (m_darkTheme == enabled) {
        return;
    }
    m_darkTheme = enabled;
    m_settings.setValue("darkTheme", enabled);
    emit darkThemeChanged(enabled);
}

void SystemBridge::playAudio(const QString &word, int type)
{
    if (word.trimmed().isEmpty()) {
        return;
    }

    QUrlQuery query;
    query.addQueryItem("type", QString::number(type));
    query.addQueryItem("audio", word);
    QUrl url("http://dict.youdao.com/dictvoice");
    url.setQuery(query);

    m_player->stop();
    m_player->setSource(url);
    m_player->play();
}

void SystemBridge::onClipboardSelectionChanged()
{
    if (!m_wordingEnabled) {
        return;
    }
    const QString text = QGuiApplication::clipboard()->text(QClipboard::Selection).trimmed();
    if (text.isEmpty()) {
        return;
    }
    emit wordingSelected(text, QCursor::pos());
}
