#pragma once
#include <Arduino.h>

namespace Core2Client {

/**
 * Load persisted battery peak voltage from NVS on startup.
 * Call this once during initialization to restore health tracking across reboots.
 */
void loadBatteryPeakVoltage();

/**
 * Get the battery percentage of the unit.
 * Uses a Li-ion OCV lookup table with EMA smoothing for accuracy.
 * @return int The battery percentage (0-100)
 */
int getBatteryPercentage();

/**
 * Get the instantaneous battery discharge current in milliamps.
 * Positive values indicate the device is drawing from the battery.
 * @return float Discharge current in mA (0 if charging / on external power).
 */
float getBatteryDrawMilliamps();

/**
 * Get the raw battery voltage from the AXP192.
 * @return float Voltage in volts (typically 3.2V-4.2V)
 */
float getBatteryVoltage();

/**
 * Estimate battery health as a percentage based on observed max voltage.
 * A healthy new battery reaches ~4.2V; degraded batteries peak lower.
 * Call this periodically to track the peak seen during a session.
 * @return int Health estimate 0-100 (100 = new battery condition)
 */
int getBatteryHealth();

/**
 * Update the tracked peak voltage - call once per loop or periodically.
 * Required for getBatteryHealth() to work correctly over time.
 */
void updateBatteryPeakVoltage();

/**
 * Estimate remaining runtime in minutes for a given mode.
 * Uses the current draw and known battery capacity.
 * Returns -1 if no valid current measurement is available (e.g. charging).
 *
 * @param currentDrawMa  The expected or measured current draw in mA for the mode.
 * @return int Estimated minutes remaining, or -1 if unavailable.
 */
int estimateRuntimeMinutes(float currentDrawMa);

/**
 * Display the battery percentage on the screen.
 * Each stripe displayed on the screen represents a level of battery condition.
 */
void displayBattery();
void displayBattery(int x, int y, uint16_t backgroundColor);

} // namespace Core2Client
