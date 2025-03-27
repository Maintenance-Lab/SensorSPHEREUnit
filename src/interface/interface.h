#pragma once
#include "utils/periodicExecutor.h"

namespace Core2Client {
class State;
class Interface {
  public:
    void initialize();
    void loop(State* currentState);

    void redraw() { m_redraw = true; }

  private:
    bool m_redraw = true;
    PeriodicExecutor m_batteryRefresh = PeriodicExecutor(30000, [this] { this->redraw(); });
};
} // namespace Core2Client