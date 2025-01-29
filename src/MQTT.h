#pragma once
#include <Arduino.h>
#include "connectionStatus.h"
#include <PubSubClient.h>

namespace Core2Client {
namespace MQTT {
ConnectionStatus getConnectionStatus();
const String& getMACAddress();
extern PubSubClient s_pubSubClient;

void setupWifi();

void initialize();

void callback(char* topic, byte* payload, unsigned int length);

void reConnect();

void loop();

void hartbeat();

void writeMessage(const String& message);

void handshake();
} // namespace MQTT
} // namespace Core2Client