# M5Stack Core2 Battery Capacity

## Official Specification
**Battery: 500 mAh @ 3.7V (lithium)**

Source: https://docs.m5stack.com/en/core/core2 (Specifications table)

## Version History (Important!)
From the official M5Stack Core2 Version Change log:
- **2023.10**: "Lithium battery capacity changed from 390mAh to 500mAh"
- **2020.6**: Original release with **390 mAh** battery
- **Post Oct 2023**: **500 mAh** battery

So depending on when the unit was purchased:
- Older units (pre-Oct 2023): 390 mAh @ 3.7V
- Newer units (Oct 2023+): 500 mAh @ 3.7V

## M5GO Bottom2 Also Has a Battery
From official M5GO Bottom2 docs:
- The M5GO Bottom2 base also contains a **500 mAh** lithium battery with its own TP4057 charging IC
- When stacked, this provides an additional 500 mAh

## Charging Parameters (official, for Core2 with AXP192)
- Charging current: 219 mA (0.219A)
- Fully charged current when powered OFF: 55 mA (0.055A)
- Fully charged current when powered ON: 147 mA (0.147A)

## Energy Content
- 500 mAh × 3.7V = 1.85 Wh
- 390 mAh × 3.7V = 1.44 Wh (older units)

## Sources
- M5Stack Core2 official docs: https://docs.m5stack.com/en/core/core2
- M5Stack Base M5GO Bottom2 official docs: https://docs.m5stack.com/en/base/m5go_bottom2
