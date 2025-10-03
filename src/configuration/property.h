#pragma once
#include <Arduino.h>

namespace Core2Client {
struct Property {
    String type;             // Measurement type "temperature", "humidity", etc.
    String alias;            // Alias for the measurement, e.g., "temp", "hum", etc.
    String unit;             // Unit of measurement "C", "F", "%", etc.
    String accuracy = "";    // Accuracy of the measurement
    float minValue = 0.0;    // Minimum value for the measurement
    float maxValue = 100.0;  // Maximum value for the measurement
    bool isActive = true;    // Is the measurement active?

    Property(const String& t,const String& a, const String& u, String acc = "", float minVal = 0.0, float maxVal = 100.0, bool active = true)
        : type(t), alias(a), unit(u), accuracy(acc), minValue(minVal), maxValue(maxVal), isActive(active) {}
};
} // namespace Core2Client
