#pragma once

namespace Core2Client {
#define FIRMWARE_VERSION "0.0.1"
#define ENABLE_DEBUG_LOGGING true     // Enable debug logging for development and debugging purposes
#define START_WITHOUT_VALIDATION true // Start measurements without requiring configuration validation
#define MAX_JSON_SIZE 512             // Maximum size for JSON documents used in communication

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
} // namespace MQTTTopics

} // namespace Core2Client