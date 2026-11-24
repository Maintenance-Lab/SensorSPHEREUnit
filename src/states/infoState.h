#pragma once
#include "core/context.h"
#include "states/state.h"

namespace Core2Client {

// InfoState toont een volledig scherm met:
//  - MAC-adres
//  - Lab herkomst
//  - Huidig stroomverbruik (mA)
//  - Batterijspanning en gezondheid
//  - Geschatte resterende looptijd in Idle, Field en Online mode
// Bereikbaar via de "i"-knop in de header vanuit elk scherm.
class InfoState : public State {
  public:
    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    bool isFullScreen() const override { return true; }
    DEFINE_STATE_NAME(InfoState);

    // Called by Context before switching to this state so we know where to go back.
    void setPreviousStateType(StateType type) { m_previousStateType = type; }

  private:
    StateType m_previousStateType = StateType::MODE_SELECT;

    // Expected current draw per mode (mA) used for runtime estimates.
    // These are conservative averages based on measured system behaviour:
    //   Idle (screen on, WiFi active, LEDs on):        ~180 mA
    //   Field logging (CPU 80 MHz, WiFi off, LEDs on): ~150 mA
    //   Online measuring (WiFi+MQTT active):           ~220 mA
    static constexpr float IDLE_DRAW_MA    = 180.0f;
    static constexpr float FIELD_DRAW_MA   = 150.0f;
    static constexpr float ONLINE_DRAW_MA  = 220.0f;

    void drawCell(int x, int y, int width, const char* label, const String& value, uint16_t valueColor, uint16_t bg, uint8_t valueFont = 2);
    void drawSectionTitle(int x, int y, int width, const char* title, uint16_t color, uint16_t bg);
};

} // namespace Core2Client
