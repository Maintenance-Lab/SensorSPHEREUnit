#pragma once
#include "M5Core2.h"
#include <Arduino.h>
#include <cstdint>
#include <functional>
#include <string>

//Roald & Erwin Utility header
namespace rowin {

//Formatted print to serial
template <typename... Args> static void print(const char *format, Args... args) {
  char buffer[256];
  snprintf(buffer, sizeof(buffer), format, args...);
  Serial.print(buffer);
}

template <typename... Args> static void println(const char *format, Args... args) {
  print(format, args...);
  Serial.print("\n");
}

//Very simple button for debugging purposes
class Button {
public:
  const uint32_t m_borderWidth = 2;
  bool m_pressed = false;
  bool m_redraw = true;
  uint32_t m_x, m_y;
  uint32_t m_width, m_height;
  std::string m_content;
  std::function<void()> m_callback;

  Button(uint32_t x, uint32_t y, uint32_t width, uint32_t height, const std::string &content, std::function<void()> callback)
      : m_x(x), m_y(y), m_width(width), m_height(height), m_content(content), m_callback(callback) {}

  void draw() {
    if (m_redraw) {
      M5.Lcd.fillRoundRect(m_x, m_y, m_width, m_height, 8, 0x0000);
      uint32_t twiceBorderWidth = m_borderWidth * 2;
      M5.Lcd.fillRoundRect(m_x + m_borderWidth, m_y + m_borderWidth, m_width - twiceBorderWidth, m_height - twiceBorderWidth, 8, m_pressed ? 0xdefb : 0xa514);
      M5.Lcd.drawCentreString(m_content.c_str(), m_x + m_width / 2, m_y + m_height / 2 - 10, 2);
      m_redraw = false;
    }
  }

  void checkButtonPress() {
    bool oldPressed = m_pressed;
    m_pressed = false;
    TouchPoint_t pos = M5.Touch.getPressPoint();
    if (pos.x >= m_x && pos.x <= (m_x + m_width) && pos.y >= m_y && pos.y <= (m_y + m_height)) {
      m_pressed = true;
    }
    if (m_pressed != oldPressed) {
      m_redraw = true;
      if (m_pressed && !oldPressed)
        m_callback();
    }
  }
};

//Executes a function at the given interval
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
} // namespace rowin