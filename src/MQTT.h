#pragma once

#include "utils/logging.h"
#include <PubSubClient.h>
#include <WiFi.h>

namespace Core2Client {
namespace MQTT {
static String MAC = "";

void setupWifi();

void initialize();

void callback(char* topic, byte* payload, unsigned int length);

void reConnect();

void loop();

void writeMessage(const std::string& message);
} // namespace MQTT
} // namespace Core2Client