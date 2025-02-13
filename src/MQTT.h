#pragma once
#include <Arduino.h>
#include "connectionStatus.h"

namespace Core2Client {
namespace MQTT {
ConnectionStatus getConnectionStatus();
const String& getMACAddress();

void setupWifi();

void initialize();

void callback(char* topic, byte* payload, unsigned int length);

void reConnect();

void loop();

void heartbeat();

void writeMessage(const String& message);

void writeMessageOnTopic(const String& topic, const String& message);

void handshake();
} // namespace MQTT
} // namespace Core2Client