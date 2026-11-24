#include "states/modeSelectState.h"
#include "core/context.h"
#include "hardware/bottom2Led.h"
#include <M5Core2.h>

namespace Core2Client {
namespace {
void drawCard(int x, uint16_t color, const char* title, const char* detail) {
    M5.Lcd.fillRoundRect(x, 78, 96, 116, 8, color);
    M5.Lcd.setTextColor(TFT_WHITE, color);
    M5.Lcd.setTextSize(2);
    M5.Lcd.drawCentreString(title, x + 48, 98, 2);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawCentreString(detail, x + 48, 143, 2);
    M5.Lcd.drawCentreString("TAP", x + 48, 170, 2);
}
}

void ModeSelectState::enter(Context& ctx) {
    ctx.getInterface().redraw();
}

void ModeSelectState::loop(Context& ctx) {
    Bottom2Led::update();
    Event& event = M5.Buttons.event;
    if (!(event & E_RELEASE) || event.to.y < 70 || event.to.y > 205) return;
    if (event.to.x < 106) ctx.changeState(StateType::CONFIG_WIFI);
    else if (event.to.x < 213) ctx.changeState(StateType::DEMO);
    else ctx.changeState(StateType::FIELD_LOGGING);
}

void ModeSelectState::exit(Context& ctx) { (void)ctx; }

void ModeSelectState::draw(Interface& interface) {
    (void)interface;
    M5.Lcd.fillScreen(TFT_BLACK);
    interface.drawHeader(M5.Lcd.color565(86, 220, 190), "Select");
    interface.drawFooter();
    M5.Lcd.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Lcd.setTextSize(2);
    M5.Lcd.drawCentreString("Choose operating mode", 160, 34, 2);

    drawCard(8, M5.Lcd.color565(23, 104, 172), "ONLINE", "SensorSPHERE");
    drawCard(112, M5.Lcd.color565(126, 65, 180), "DEMO", "Display only");
    drawCard(216, M5.Lcd.color565(17, 132, 101), "FIELD", "Log to SD");

    M5.Lcd.setTextColor(TFT_LIGHTGREY);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawCentreString("Tap a mode on the screen", 160, 207, 2);
}
} // namespace Core2Client
