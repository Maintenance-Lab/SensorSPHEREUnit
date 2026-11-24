# M5GO Bottom2 LED Bar Power Consumption

## Hardware Confirmed
- Official M5Stack docs confirm: SK6812 x 10 LEDs
- Source: https://docs.m5stack.com/en/base/m5go_bottom2
- LED type: SK6812 (RGB, 5050 package, NeoPixel-compatible protocol)
- Data pin: Core2 G25

## SK6812 LED Specifications (from datasheet and Adafruit/industry standard figures)

### Per-LED current at 5V:
| Color/Mode | Current per LED |
|---|---|
| Full white (R+G+B all at 255) | ~60 mA max |
| Full red only | ~20 mA |
| Full green only | ~20 mA |
| Full blue only | ~20 mA |
| Single color (one channel) | ~20 mA |
| Typical mixed color use | ~15-20 mA |

Note: These figures are consistent across SK6812, WS2812B, and similar 5050 RGB LED families.
The Adafruit NeoPixel guide (authoritative industry reference) states:
"Each individual NeoPixel draws up to 60 milliamps at maximum brightness white (red + green + blue)."
Source: https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels

## 10-LED Bar Total Current

### Full white (all 10 LEDs, RGB all at max 255):
- 10 LEDs × 60 mA = **600 mA** (absolute maximum, 5V rail)
- This is a worst-case theoretical figure

### Typical use (mixed colors, ~1/3 brightness average):
- Adafruit rule of thumb: 20 mA per LED for typical mixed-color use
- 10 LEDs × 20 mA = **200 mA** typical

### Single saturated color (all 10, one channel full):
- 10 LEDs × 20 mA = **200 mA**

### Dim/low brightness indicator use (~10-25% brightness):
- ~6-15 mA per LED
- 10 LEDs × 6-15 mA = **60-150 mA**

## Important: Voltage rail consideration
The SK6812 on the M5GO Bottom2 is powered from the 5V bus.
The M5Stack Core2 battery outputs 3.7V (nominal), so the 5V rail comes from USB or the boost converter.
When running from battery via the AXP192 boost, efficiency losses apply — actual battery draw will be ~1.35x the LED draw at 5V (accounting for ~74% boost efficiency).

## Example calculation:
Full white, 10 LEDs, from battery:
- LED draw at 5V: 600 mA
- Battery current at 3.7V (boost ~74% eff): 600 mA × 5V / (3.7V × 0.74) ≈ **1097 mA from battery**
This is very high and not recommended for sustained use with the 500mAh battery.

## Sources
- M5Stack Base M5GO Bottom2 official docs: https://docs.m5stack.com/en/base/m5go_bottom2
- Adafruit NeoPixel Power Guide: https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels
- SK6812 is electrically equivalent to WS2812B for power purposes; industry-standard 60mA/LED at full white is well-established
