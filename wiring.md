# Wiring Guide

## 1. Four LDR voltage dividers

Build four identical voltage dividers. For each sensor:

```text
Arduino 5V
   |
  LDR
   |
   +---------- Arduino analog input (A0/A1/A2/A3)
   |
  10 kΩ
   |
Arduino GND
```

| Quadrant sensor | Analog input |
|---|---|
| Top-left | A0 |
| Top-right | A1 |
| Bottom-left | A2 |
| Bottom-right | A3 |

Place the sensors in a square around a small cross-shaped shade. The shade helps create a measurable difference when the panel is not facing the light.

## 2. Servo motors

| Connection | Horizontal servo | Vertical servo |
|---|---|---|
| Signal (orange/yellow) | D9 | D10 |
| VCC (red) | External regulated +5 V | External regulated +5 V |
| GND (brown/black) | Common GND | Common GND |

Connect the external 5 V supply ground to Arduino GND. The servo supply must be suitable for the current drawn by both servos. Do not connect the external +5 V rail to the Arduino 5 V output.

## 3. Power

- Arduino Uno: USB during programming/testing, or a suitable regulated input.
- Servos: separate regulated 5 V supply with adequate current capacity.
- LDR dividers: Arduino 5 V and GND.
- All grounds must be connected together.

## 4. First test

1. Disconnect the servo horns from the mechanical frame.
2. Power the Arduino and servo supply.
3. Upload `src/SmartSolarTracker.ino`.
4. Open Serial Monitor at 9600 baud.
5. Shade one LDR at a time and observe sensor readings and servo movement.
6. If an axis moves in the wrong direction, set the matching `*_REVERSED` constant to `true`.
7. Attach the mechanism only after confirming safe movement and setting servo limits.

**Safety:** Keep fingers clear of servo linkages. Do not force a servo against a mechanical stop. Test the panel mount without the solar panel first.
