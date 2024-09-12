#pragma once
#include <Arduino.h>

namespace Core2Client{
    struct SensorSPHEREConfig {
    String m_networkSSID;
    String m_networkPassword; // This should not be plaintext
};
}