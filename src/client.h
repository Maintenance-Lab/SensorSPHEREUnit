#pragma once

namespace core2client {
enum SensorType { SINGLE, MULTIPLEXER };

void detectSensors(SensorType sensorType);
void setup();
void loop();
} // namespace core2client