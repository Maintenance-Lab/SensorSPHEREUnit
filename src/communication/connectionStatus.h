#pragma once
#include <Arduino.h>

namespace Core2Client {
enum ConnectionStatus { DISCONNECTED, WIFICONNECTED, MQTTCONNECTED };
inline String ConnectionStatusToString(ConnectionStatus status) {
    switch (status) {
    case DISCONNECTED:
        return "disconnected";
    case WIFICONNECTED:
        return "WiFi connected";
    case MQTTCONNECTED:
        return "MQTT connected";
    }
    return "";
}
}