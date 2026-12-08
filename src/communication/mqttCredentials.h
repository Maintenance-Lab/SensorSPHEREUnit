#pragma once
#include <Arduino.h>

namespace Core2Client {

/**
 * Per-Unit MQTT credentials.
 *
 * Every Unit has its own MQTT username/password, issued by the Gateway
 * administrator (see docs/mqtt-credentials.md). Nothing is hardcoded in the
 * firmware: the credentials are entered once in the WiFi setup portal and
 * stored in NVS (ESP32 Preferences, namespace "mqtt").
 *
 * The username defaults to "unit-<mac without colons>" (e.g.
 * "unit-a04e37112233"), which matches what the Gateway script generates.
 */
class MqttCredentials {
  public:
    static void load();
    static void save(const String& username, const String& password);
    static void clear();

    // True when both a username and a password are stored.
    static bool isConfigured();

    static const String& getUsername() { return s_username; }
    static const String& getPassword() { return s_password; }

    // "unit-" + lowercase MAC without colons.
    static String defaultUsername();

  private:
    static String s_username;
    static String s_password;
};

} // namespace Core2Client
