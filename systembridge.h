#ifndef SYSTEMBRIDGE_H
#define SYSTEMBRIDGE_H

#include <QObject>
#include <QPoint>
#include <QSettings>
#include <QString>

class QAudioOutput;
class QMediaPlayer;
class QMenu;
class QSystemTrayIcon;
class EventMonitor;

class SystemBridge : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool wordingEnabled READ wordingEnabled WRITE setWordingEnabled NOTIFY wordingEnabledChanged)
    Q_PROPERTY(bool trayEnabled READ trayEnabled WRITE setTrayEnabled NOTIFY trayEnabledChanged)
    Q_PROPERTY(bool darkTheme READ darkTheme WRITE setDarkTheme NOTIFY darkThemeChanged)
    Q_PROPERTY(QString systemLanguage READ systemLanguage CONSTANT)

public:
    explicit SystemBridge(QObject *parent = nullptr);
    ~SystemBridge() override;

    bool wordingEnabled() const;
    bool trayEnabled() const;
    bool darkTheme() const;
    QString systemLanguage() const;

    Q_INVOKABLE void playAudio(const QString &word, int type);

public slots:
    void setWordingEnabled(bool enabled);
    void setTrayEnabled(bool enabled);
    void setDarkTheme(bool enabled);

signals:
    void wordingSelected(const QString &text, const QPoint &pos);
    void globalButtonPressed(int x, int y);
    void openRequested();
    void quitRequested();
    void wordingEnabledChanged(bool enabled);
    void trayEnabledChanged(bool enabled);
    void darkThemeChanged(bool enabled);

private slots:
    void onClipboardSelectionChanged();

private:
    QSettings m_settings;
    QSystemTrayIcon *m_trayIcon;
    QMenu *m_trayMenu;
    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
    EventMonitor *m_monitor;
    bool m_wordingEnabled;
    bool m_trayEnabled;
    bool m_darkTheme;
    QString m_systemLanguage;

    Q_DISABLE_COPY(SystemBridge)
};

#endif // SYSTEMBRIDGE_H
