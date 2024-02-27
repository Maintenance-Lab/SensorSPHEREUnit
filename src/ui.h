#pragma once
#include "lvgl.h"
#include <vector>
#include <string>

namespace core2client {
void setupSensorScreen(std::vector<std::string> sensorNames, bool multiplexerConnected);
void setupUserInterface();
void updateUserInterface();
}