#pragma once
#include "config.h"
#include "sensorManager.h"

namespace Core2Client {

class Client {
  public:
    static SensorSPHEREConfig& getConfig() { return s_config; }

  private:
    static SensorSPHEREConfig s_config;
    SensorManager m_sensorManager;
    bool screenOn = false;

    /**
     * Switches the LCD screen on or off based on button input.
     */
    void updateScreenState();

  public:
    /**
     * Initializes the system.
     * This function is responsible for setting up the sensor registry, initializing the M5Core2 module,
     * setting up the user interface, and discovering and registering sensors.
     */
    void setup();

    /**
     * Main loop of the application.
     * This function continuously updates the state of the M5Core2 module and the user interface.
     * It should be called repeatedly to ensure the application responds to user input and sensor updates.
     */
    void loop();

    /**
     * Discovers and registers all connected sensors.
     * This function scans the available I2C channels and registers any sensors it finds.
     */

    SensorManager& getSensorManager() { return m_sensorManager; }
};
} // namespace Core2Client