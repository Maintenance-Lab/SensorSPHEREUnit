#pragma once

namespace Core2Client {
#define FIRMWARE_VERSION "V2.2026-11-19"
#define ENABLE_DEBUG_LOGGING true // Enable debug logging for development and debugging purposes
#define START_WITHOUT_VALIDATION true // Start measurements without requiring configuration validation
#define MAX_JSON_SIZE 512 // Maximum size for JSON documents used in communication
#define CONFIGURATION_VALIDATION_DURATION 5000 // Duration in milliseconds for configuration validation

#define SDA_INTERNAL 21
#define SCL_INTERNAL 22
#define SDA_EXTERNAL 32
#define SCL_EXTERNAL 33

// MQTT topics stored here for easy access and modification
// This also compiles the string isnto read-only program memory, which has zero runtime cost
namespace MQTTCategories {
constexpr char OPERATION[] = "op";
constexpr char INTERFACE[] = "interface";
} // namespace MQTTCategories

namespace MQTTTopics {
constexpr char VALIDATECONFIGURATION[] = "validateConfiguration";
constexpr char START[] = "start";
constexpr char STOP[] = "stop";
constexpr char HEARTBEAT[] = "heartbeat";
constexpr char HANDSHAKEHELLO[] = "handshake/hello";
constexpr char HANDSHAKEACK[] = "handshake/ack";
constexpr char VALIDATECONFIGURATIONRESULT[] = "validateConfigurationResult";
} // namespace MQTTTopics

} // namespace Core2Client