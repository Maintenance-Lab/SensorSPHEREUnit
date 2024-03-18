#pragma once
#include "lvgl.h"
#include <vector>
#include <string>

namespace Core2Client {
void setupSensorScreen(std::vector<std::string> sensorNames, bool multiplexerConnected);
void setupUserInterface();
void updateUserInterface();
}