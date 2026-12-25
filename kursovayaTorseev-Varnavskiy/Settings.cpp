#include "Settings.h"
#include <QStandardPaths>

Settings::Settings(QObject* parent): QObject(parent), settings("MyCompany", "Player"){}

void Settings::setVolume(float volume) {
    settings.setValue("audio/volume", volume);
}

float Settings::volume() const {
    return settings.value("audio/volume", 0.5f).toFloat();
}

void Settings::setLastDirectory(const QString& dir) {
    settings.setValue("paths/lastDir", dir);
}

bool Settings::darkThemeEnabled() const {
    return settings.value("ui/darkTheme", false).toBool();
}

void Settings::setDarkThemeEnabled(bool enabled) {
    settings.setValue("ui/darkTheme", enabled);
}

QString Settings::lastDirectory() const {
    return settings.value("paths/lastDir", QStandardPaths::writableLocation(QStandardPaths::MusicLocation)).toString();
}

void Settings::setTheme(const QString& themeName) {
    settings.setValue("ui/theme", themeName);
}

QString Settings::theme() const {
    return settings.value("ui/theme", "dark").toString();
}

bool Settings::normalizationEnabled() const {
    return settings.value("audio/normalize", true).toBool();
}

void Settings::setNormalizationEnabled(bool enabled) {
    settings.setValue("audio/normalize", enabled);
}

QString Settings::videoResolution() const {
    return settings.value("video/resolution", "Auto").toString();
}

void Settings::setVideoResolution(const QString &res) {
    settings.setValue("video/resolution", res);
}
