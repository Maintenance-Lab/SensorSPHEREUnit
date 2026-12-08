#include "communication/mqttCredentials.h"
#include "utils/logging.h"
#include <Preferences.h>
#include <WiFi.h>

namespace Core2Client {

static const char* PREF_NAMESPACE = "mqtt";
static const char* PREF_USER = "user";
static const char* PREF_PASS = "pass";

String MqttCredentials::s_username;
String MqttCredentials::s_password;

void MqttCredentials::load() {
    Preferences prefs;
    prefs.begin(PREF_NAMESPACE, true);
    s_username = prefs.getString(PREF_USER, "");
    s_password = prefs.getString(PREF_PASS, "");
    prefs.end();

    LOG("[MQTT] Credentials ");
    LOGLN(isConfigured() ? ("loaded for user " + s_username) : String("not configured"));
}

void MqttCredentials::save(const String& username, const String& password) {
    Preferences prefs;
    prefs.begin(PREF_NAMESPACE, false);
    prefs.putString(PREF_USER, username);
    prefs.putString(PREF_PASS, password);
    prefs.end();

    s_username = username;
    s_password = password;
    LOGLN("[MQTT] Credentials saved for user " + username);
}

void MqttCredentials::clear() {
    Preferences prefs;
    prefs.begin(PREF_NAMESPACE, false);
    prefs.clear();
    prefs.end();

    s_username = "";
    s_password = "";
    LOGLN("[MQTT] Credentials cleared");
}

bool MqttCredentials::isConfigured() { return s_username.length() > 0 && s_password.length() > 0; }

String MqttCredentials::defaultUsername() {
    String mac = WiFi.macAddress();
    mac.replace(":", "");
    mac.toLowerCase();
    return "unit-" + mac;
}

} // namespace Core2Client
