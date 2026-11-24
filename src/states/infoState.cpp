#include "states/infoState.h"
#include "communication/MQTT.h"
#include "core/context.h"
#include "storage/battery.h"
#include <M5Core2.h>

namespace Core2Client {

namespace {

// Converts minutes into a human-readable "Xh Ym" or "Ym" string.
String formatRuntime(int minutes) {
    if (minutes < 0) return "N/A";
    if (minutes >= 60) {
        return String(minutes / 60) + "h " + String(minutes % 60) + "m";
    }
    return String(minutes) + "m";
}

// Draws a rounded-rect button at the bottom of the screen.
void drawButton(int x, int width, uint16_t color, const char* text) {
    M5.Lcd.fillRoundRect(x, 199, width, 29, 6, color);
    M5.Lcd.setTextColor(TFT_WHITE, color);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawCentreString(text, x + width / 2, 208, 2);
}

} // namespace

void InfoState::enter(Context& ctx) {
    ctx.getInterface().redraw();
}

void InfoState::loop(Context& ctx) {
    Event& event = M5.Buttons.event;
    bool tap = event & E_RELEASE;
    if (!tap) return;

    // Single "BACK" button at the bottom-right — returns to previous state.
    if (event.to.y >= 198 && event.to.x >= 213) {
        ctx.changeState(m_previousStateType);
    }
}

void InfoState::exit(Context& ctx) {
    (void)ctx;
}

void InfoState::draw(Interface& interface) {
    uint16_t accent = M5.Lcd.color565(86, 220, 190);   // teal
    uint16_t panel  = M5.Lcd.color565(17, 31, 35);     // slightly lighter panel

    M5.Lcd.fillScreen(TFT_BLACK);
    interface.drawHeader(accent, "Device Info");
    interface.drawFooter();

    // --- Collect values ---
    float currentMa = getBatteryDrawMilliamps();
    float voltage   = getBatteryVoltage();
    int pct         = getBatteryPercentage();
    int health      = getBatteryHealth();
    String mac      = MQTT::getMACAddress();

    int runtimeIdle   = estimateRuntimeMinutes(IDLE_DRAW_MA);
    int runtimeField  = estimateRuntimeMinutes(FIELD_DRAW_MA);
    int runtimeOnline = estimateRuntimeMinutes(ONLINE_DRAW_MA);
    int runtimeLive   = estimateRuntimeMinutes(currentMa);  // Live estimate based on actual draw

    // Colours
    uint16_t healthColor = (health < 0)  ? TFT_LIGHTGREY
                         : (health > 70) ? TFT_GREEN
                         : (health > 40) ? TFT_YELLOW
                                         : TFT_RED;
    uint16_t currentColor = (currentMa < 200.0f) ? M5.Lcd.color565(153, 246, 228)
                          : (currentMa < 300.0f) ? TFT_YELLOW
                                                 : TFT_RED;
    uint16_t chargeColor = pct > 50 ? TFT_GREEN : pct > 20 ? TFT_YELLOW : TFT_RED;

    // --- Two column blocks ---
    // Left block: identity + battery.  Right block: runtime estimates.
    const int TOP   = 31;
    const int BOT   = 193;           // leave room above the back button row (199)
    const int LX    = 6;             // left block x
    const int LW    = 198;           // left block width (wider: holds MAC + lab text)
    const int RX    = 208;           // right block x
    const int RW    = 106;           // right block width

    M5.Lcd.fillRoundRect(LX, TOP, LW, BOT - TOP, 6, panel);
    M5.Lcd.fillRoundRect(RX, TOP, RW, BOT - TOP, 6, panel);

    // === LEFT COLUMN ===
    int ly = TOP + 6;
    const int CELL_H = 26;
    drawSectionTitle(LX + 10, ly, LW - 20, "DEVICE", accent, panel); ly += 15;
    drawCell(LX + 10, ly, LW - 20, "MAC", mac, accent, panel, 1);             ly += 22;
    drawCell(LX + 10, ly, LW - 20, "Lab", "Maintenance Lab (JMH04E01)", TFT_WHITE, panel, 1); ly += 24;

    drawSectionTitle(LX + 10, ly, LW - 20, "BATTERY", accent, panel); ly += 15;
    // Battery cells in a 2x2 mini-grid inside the left block.
    int halfW = (LW - 20) / 2;
    drawCell(LX + 10,          ly, halfW, "Voltage", String(voltage, 2) + " V", TFT_WHITE,   panel);
    drawCell(LX + 10 + halfW,  ly, halfW, "Charge",  String(pct) + "%",         chargeColor, panel); ly += CELL_H + 4;
    drawCell(LX + 10,          ly, halfW, "Draw",    String(currentMa, 0) + " mA", currentColor, panel);
    String healthStr = (health < 0) ? "Measuring" : (String(health) + "%");
    drawCell(LX + 10 + halfW,  ly, halfW, "Health",  healthStr,                  healthColor, panel);

    // === RIGHT COLUMN ===
    int ry = TOP + 6;
    drawSectionTitle(RX + 10, ry, RW - 20, "RUNTIME", accent, panel); ry += 18;
    drawCell(RX + 10, ry, RW - 20, "Idle",   formatRuntime(runtimeIdle),   TFT_WHITE, panel); ry += 36;
    drawCell(RX + 10, ry, RW - 20, "Field",  formatRuntime(runtimeField),  TFT_WHITE, panel); ry += 36;
    drawCell(RX + 10, ry, RW - 20, "Online", formatRuntime(runtimeOnline), TFT_WHITE, panel); ry += 36;
    drawCell(RX + 10, ry, RW - 20, "Now",    formatRuntime(runtimeLive),   M5.Lcd.color565(153, 246, 228), panel);

    // Back button
    drawButton(216, 96, M5.Lcd.color565(49, 55, 72), "BACK");
}

void InfoState::drawSectionTitle(int x, int y, int width, const char* title, uint16_t color, uint16_t bg) {
    (void)width;
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(color, bg);
    M5.Lcd.drawString(title, x, y, 1);
}

void InfoState::drawCell(int x, int y, int width, const char* label, const String& value, uint16_t valueColor, uint16_t bg, uint8_t valueFont) {
    // Label (small, grey) on top, value below — stacked so there is no large
    // horizontal gap between label and value.
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(M5.Lcd.color565(130, 150, 160), bg);
    M5.Lcd.drawString(label, x, y, 1);
    M5.Lcd.setTextColor(valueColor, bg);
    M5.Lcd.drawString(value, x, y + 10, valueFont);
    (void)width;
}

} // namespace Core2Client
