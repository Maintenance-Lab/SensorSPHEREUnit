#pragma once
#include "utils/logging.h"
#include <M5Core2.h>

namespace Core2Client {
class ExecutionTimer {
  private:
    unsigned long startMillis;

  public:
    ExecutionTimer() { startMillis = millis(); }

    void print(const String& timerName = "") {
        unsigned long now = millis();
        unsigned long elapsed = now - startMillis;

        if (timerName.length() == 0)
            return;
        if (timerName != "") {
            LOG(timerName);
            LOG(": ");
        }

        LOG(elapsed);
        LOGLN(" ms");
    }
};
} // namespace Core2Client