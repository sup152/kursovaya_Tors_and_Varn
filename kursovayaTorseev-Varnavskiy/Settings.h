#ifndef SETTINGS_H
#define SETTINGS_H
#include <QObject>
#include <QSettings>
#include <QString>

class Settings : public QObject{
    Q_OBJECT
public:
    explicit Settings(QObject* parent = nullptr);
    void setVolume(float volume);
    float volume() const;

    void setLastDirectory(const QString& dir);
    QString lastDirectory() const;

    void setTheme(const QString& themeName);
    QString theme() const;

    bool normalizationEnabled() const;
    void setNormalizationEnabled(bool enabled);

    bool darkThemeEnabled() const;
    void setDarkThemeEnabled(bool enabled);

    QString videoResolution() const;
    void setVideoResolution(const QString &res);

private:
    QSettings settings;
};

#endif
