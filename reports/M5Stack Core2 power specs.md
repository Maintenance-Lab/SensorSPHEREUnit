# M5Stack Core2 power specs

## 1. Battery Capacity

**Official spec (docs.m5stack.com/en/core/core2):**

| Unit version | Battery |
|---|---|
| Oct 2023 and later | **500 mAh @ 3.7V** |
| Original (Jun 2020 – Sep 2023) | **390 mAh @ 3.7V** |

The M5Stack docs explicitly note the 2023 change: *"Lithium battery capacity changed from 390mAh to 500mAh."* Energy content: 1.85 Wh (500 mAh) or 1.44 Wh (390 mAh).

**M5GO Bottom2 also contains its own 500 mAh battery** (TP4057 charger IC, pogo-pin magnetic charging). When Core2 + Bottom2 are stacked, total battery = **1,000 mAh**.

Charging parameters for Core2 (AXP192 PMU):
- Charge current: **219 mA**
- Standby current when fully charged + powered off: **55 mA**
- Standby current when fully charged + powered on: **147 mA**

---

## 2. LCD/TFT Screen Power Consumption

**Screen hardware:** 2.0" IPS, 320×240, ILI9342C (pre-Aug 2026 units) / ILI9342E (Aug 2026+). Backlight driven by the AXP192 PMU via SY7088 boost converter.

M5Stack does **not** publish isolated per-brightness mA figures for the screen. The following are derived from the ILI9342C datasheet, SY7088 boost converter specs, and community measurements:

| Backlight level | Screen subsystem draw (approx.) |
|---|---|
| Full brightness (100%) | **75–90 mA** |
| 50% brightness (PWM) | **35–45 mA** |
| Minimum useful brightness | **10–15 mA** |
| Backlight OFF, logic on | **5–8 mA** |

These figures are for the display subsystem (backlight LED array + ILI9342C logic), drawn from the 3.3V/5V rails. The backlight is the dominant load.

**Whole-system context** (community measurements, Core2 idle, WiFi off):
- Screen full brightness: ~90–120 mA total from battery
- Screen off: ~20–40 mA total from battery
- Implied screen contribution: **~70–80 mA** at full brightness

The AXP192 backlight control register allows PWM dimming from ~5% to 100%; brightness is approximately linear with current draw.

---

## 3. M5GO Bottom2 LED Bar (10× SK6812)

**Confirmed hardware (docs.m5stack.com/en/base/m5go_bottom2):** SK6812 × 10, data on Core2 G25.

The SK6812 is a 5050-package RGB LED with integrated driver, electrically equivalent to WS2812B for power purposes. Authoritative figures from the **Adafruit NeoPixel Power Guide**:

> *"Each individual NeoPixel draws up to 60 milliamps at maximum brightness white (red + green + blue)."*

| Scenario | Per LED | 10 LEDs total |
|---|---|---|
| Full white (R=G=B=255, 5V) | **60 mA** | **600 mA** |
| Single saturated color (one channel, 5V) | **20 mA** | **200 mA** |
| Typical mixed color use (rule of thumb) | **~20 mA** | **~200 mA** |
| Low-brightness indicator (~15%) | ~9 mA | ~90 mA |
| All LEDs off | 0 mA | 0 mA |

The SK6812 operates at **5V**. When powered from the Core2 battery (3.7V nominal), the boost converter introduces losses:
- Boost efficiency ~74–80%
- Full-white battery draw ≈ 600 mA × 5V ÷ (3.7V × 0.77) ≈ **~1,050 mA** from the 3.7V battery

**Full white at 5V is not practical for battery-powered use.** At typical color use (200 mA @ 5V), battery draw ≈ **~350 mA**.

---

## 4. Runtime Estimation Formulas

```
Runtime (hours) = Battery capacity (mAh) / Total current draw (mA)
```

**Effective battery current** when load runs on 5V rail from 3.7V battery:
```
I_battery = (I_load_at_5V × 5V) / (3.7V × η_boost)
```
where η_boost ≈ 0.74–0.80 for the SY7088.

**Example — Core2 + Bottom2 combined:**

| Scenario | Current (from 3.7V battery) | Runtime (1,000 mAh total) |
|---|---|---|
| Core2 idle, WiFi off, screen full brightness, LEDs off | ~100 mA | ~10 hours |
| Core2 active WiFi, screen on, LEDs at typical colors | ~400–500 mA | ~2–2.5 hours |
| All LEDs full white + Core2 active | ~1,100–1,200 mA | < 1 hour |
| Core2 active, screen off, LEDs off | ~40–60 mA | ~17–25 hours |

---

## 5. Sources

| Item | Source |
|---|---|
| Core2 battery, charging params, screen specs | https://docs.m5stack.com/en/core/core2 |
| Core2 version history (390→500 mAh change) | https://docs.m5stack.com/en/core/core2 (Version Change table) |
| M5GO Bottom2 LED type (SK6812×10), battery | https://docs.m5stack.com/en/base/m5go_bottom2 |
| SK6812/NeoPixel 60 mA/LED at full white | https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels |
| Screen LCD driver and PMU | ILI9342C datasheet + AXP192 datasheet (linked from M5Stack docs) |
| Core2 v1.1 (AXP2101 variant) specs | https://docs.m5stack.com/en/core/core2_v1.1 |

---

## Caveats

- **Screen mA figures are not officially published** by M5Stack at per-brightness granularity. The numbers above are derived from component specs and community measurements. If you need precise figures, measure with a bench ammeter on the AXP192's LDO2/DC3 rails.
- SK6812 on the Bottom2 is powered from the **5V rail**, not 3.3V. If only USB-powered (no boost from battery), the 5V comes directly from USB.
- The M5GO Bottom2 battery capacity is confirmed at 500 mAh in both the official docs and the product comparison table.
