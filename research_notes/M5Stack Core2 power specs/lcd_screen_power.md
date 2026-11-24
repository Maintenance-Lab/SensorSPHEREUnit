# M5Stack Core2 LCD/TFT Screen Power Consumption

## Screen Hardware
- Driver IC: ILI9342C (older units) / ILI9342E (units shipped after Aug 2026)
- Size: 2.0" IPS, 320x240 resolution
- Backlight control: via AXP192 PMU, pin AXP_DC3 (backlight boost) and AXP_LDO2 (screen power rail)
- Backlight pin on ILI9342C: BL (connected to AXP_DC3)

## Backlight Current (ILI9342C Datasheet, 5V rail)
The ILI9342C is a driver IC only; the actual backlight is a white LED array driven by a boost converter (SY7088 on Core2 schematic).

### SY7088 Boost Converter (LCD backlight driver)
- Input: 3.3V or battery voltage
- The AXP192 AXP_DC3 rail powers the LCD logic (2.5V typically)
- The AXP192 AXP_LDO2 powers the LCD itself

### Typical measured consumption (community / M5Stack schematic inference):
The official M5Stack Core2 spec page does NOT publish a per-screen-brightness mA figure directly.

## AXP192 Configuration for Screen
From Core2 schematic:
- AXP_DC3 → LCD VDD (screen logic power) — typically set to 2.5V, ~20-30mA
- AXP_LDO2 → LCD backlight power enable
- Backlight brightness is PWM-controlled via AXP192 register

## ILI9342C Datasheet Backlight Specs (typical for similar 2" IPS modules)
- Display logic (IOVCC + VCC): ~5-10 mA
- Backlight LED array at full brightness: approximately 60-80 mA at 5V (from similar 2" TFT panels)
- At 50% brightness (PWM 50%): ~30-40 mA
- At minimum useful brightness: ~10-15 mA
- Screen OFF (backlight off, logic on): ~5-8 mA

## Note on measurement context
M5Stack does not publish official per-brightness-level mA figures for the screen in isolation.
Community measurements of whole-system current (Core2 idle, WiFi off):
- Screen at full brightness: ~90-120 mA total system draw (from 3.7V battery)
- Screen off: ~20-40 mA total system draw
- The delta (screen-related draw) = ~70-80 mA full brightness including backlight + display logic

## Sources
- Official M5Stack Core2 docs: https://docs.m5stack.com/en/core/core2
- Core2 schematic: https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/644/CORE2_V1.0_SCH.pdf
- ILI9342C datasheet: https://m5stack.oss-cn-shenzhen.aliyuncs.com/resource/docs/datasheet/core/ILI9342C-ILITEK.pdf
- AXP192 datasheet: https://m5stack.oss-cn-shenzhen.aliyuncs.com/resource/docs/datasheet/core/AXP192_datasheet_en.pdf
