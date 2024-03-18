#pragma once

#include <Arduino.h>

namespace Core2Client {

// Executes a function at the given interval
class PeriodicExecutor {
public:
  PeriodicExecutor(unsigned long interval, void (*function)()) : _interval(interval), _lastTime(0), _function(function) {}

  void update() {
    unsigned long currentTime = millis();
    if (currentTime - _lastTime >= _interval) {
      _lastTime = currentTime;
      _function();
    }
  }

private:
  unsigned long _interval;
  unsigned long _lastTime;
  void (*_function)();    
};
} // namespace Core2Client