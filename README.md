# Adaptive Street Light Control Using Time and Environmental Illumination

An embedded-C project on the **LPC2148 (ARM7TDMI-S)** that switches a street light only when it is **both inside a user-set time schedule and dark**. The schedule and the real-time clock are edited on the device through an **interrupt-driven keypad menu**, so nothing has to be re-programmed when the season or the local requirements change.

> Project brief: *Vector India – Adaptive Street Light Control Using Time and Environmental Illumination*

---

## Table of contents

- [Why this project](#why-this-project)
- [Features](#features)
- [How it works](#how-it-works)
- [Hardware](#hardware)
- [Pin map](#pin-map)
- [Software and tools](#software-and-tools)
- [Repository structure](#repository-structure)
- [The menu](#the-menu)
- [The LCD display](#the-lcd-display)
- [Light sensing (LDR)](#light-sensing-ldr)
- [Build and run](#build-and-run)
- [Simulation in Proteus](#simulation-in-proteus)
- [Testing each module](#testing-each-module)
- [Known limitations](#known-limitations)
- [Possible improvements](#possible-improvements)
- [Author](#author)

---

## Why this project

Most street lights run on a fixed timer or a manual switch. A fixed timer wastes energy: sunset moves through the year, and on a dark, stormy afternoon the lights stay off when they are needed. This project uses **two conditions together**:

1. the **time** from the real-time clock must be inside the ON–OFF window, and
2. the **ambient light** measured by an LDR must be below a threshold.

The light is switched ON only when both are true, which saves energy and improves reliability.

## Features

- **RTC scheduling** with ON time and OFF time (hours, minutes **and seconds**), including windows that **cross midnight** (for example 18:00:00 to 06:00:00).
- **Ambient light sensing** with an LDR on the 10-bit ADC, converted to an approximate **lux** value.
- **Interrupt-driven configuration menu**: a switch on an external interrupt opens the menu at any moment, with no polling of the switch in the main loop.
- **On-device editing with a 4x4 keypad**, one field at a time:
  - Time: hour, minute, second
  - Date: date, month, year
  - Weekday
  - Schedule: ON and OFF time (hour, minute, second)
- **Input validation**: out-of-range values are rejected, days per month and **leap years** are handled, and the date is corrected if a month or year change makes it invalid (for example 31 to 30 or 28).
- **16x2 LCD** showing the clock, weekday, date and the street light state.
- **Start-up safety**: impossible RTC values (for example after the RTC lost its power) are detected and replaced with valid ones.

## How it works

```mermaid
flowchart TD
    A[Power on] --> B[Initialise LCD, keypad, LED, RTC, ADC, EINT0]
    B --> C{Menu requested?}
    C -- yes --> D[Run menu: edit RTC or schedule]
    D --> E[Show schedule]
    E --> F
    C -- no --> F[Read RTC time]
    F --> G[Read LDR and compute lux]
    G --> H{lux > threshold?}
    H -- yes --> I[dark = 0]
    H -- no --> J[dark = 1]
    I --> K
    J --> K{Inside ON-OFF window AND dark?}
    K -- yes --> L[Street light ON]
    K -- no --> M[Street light OFF]
    L --> N[Update LCD]
    M --> N
    N --> C
```

**Decision rule:**

```c
if (InSchedule(h, m, s) && dark)   /* inside the window AND dark */
    lightsOn = 1;
else
    lightsOn = 0;
```

**Midnight-crossing schedule:** all times are compared as seconds since midnight.

```c
if (on < off)  inside = (now >= on && now < off);    /* e.g. 08:00 to 17:00 */
else           inside = (now >= on || now < off);    /* e.g. 18:00 to 06:00 */
```


## Hardware

| Part | Purpose |
|---|---|
| LPC2148 development board | Microcontroller (ARM7TDMI-S, 12 MHz crystal, PLL to 60 MHz) |
| 16x2 character LCD (HD44780) | Display, 8-bit mode |
| 4x4 matrix keypad | Menu navigation and value entry |
| LDR with a fixed resistor | Ambient light sensing on an ADC channel |
| Push button | External interrupt that opens the menu |
| LED (active low) | Stands in for the street light |
| Coin cell (RTC backup) | Keeps the RTC registers when the main supply is off |

## Pin map

> The pins below are the ones used in this build. Check them against your board and change them in the files named in the last column.

| Function | Pin | Where to change |
|---|---|---|
| LCD data D0 to D7 | P0.8 to P0.15 | `lcd_defines.h` (`LCD_DATA`) |
| LCD RS | P0.16 | `lcd_defines.h` (`LCD_RS`) |
| LCD RW | P0.17 | `lcd_defines.h` (`LCD_RW`) |
| LCD EN | P0.4 | `lcd_defines.h` (`LCD_EN`) |
| Keypad rows | P1.16 to P1.19 | `kpm_defines.h` |
| Keypad columns | P1.20 to P1.23 | `kpm_defines.h` |
| LDR (ADC channel 1, AD0.1) | P0.28 | `ldr.c`, `adc.c` |
| Menu switch (EINT0, active low) | P0.1 | `eint.c` |
| Street light LED (active low) | P1.24 | `output.c` |

## Software and tools

- **Language:** Embedded C
- **IDE and compiler:** Keil µVision (ARM compiler)
- **Programmer:** Flash Magic (serial ISP, loads the `.hex` file)
- **Simulator (optional):** Proteus

## Repository structure

```
.
├── main.c            Main loop: schedule logic, light decision, LCD display
├── menu.c / menu.h   Interrupt-opened menu: edit time, date, day and schedule
├── rtc.c  / rtc.h    Real-time clock driver
├── ldr.c  / ldr.h    LDR reading, voltage to resistance to lux
├── adc.c  / adc.h    ADC driver (+ adc_defines.h)
├── output.c / output.h  Street light LED control
├── eint.c / eint.h   External interrupt (menu switch)
├── kpm.c  / kpm.h    4x4 keypad driver (+ kpm_defines.h)
├── lcd.c  / lcd.h    16x2 LCD driver (+ lcd_defines.h)
├── delay.c / delay.h Delay functions
├── defines.h         Bit-manipulation macros
├── types.h           Fixed-size type names (u8, u16, u32, s8, f32)
└── README.md
```

Each peripheral has its own `.c` and `.h` pair, so a module can be tested on its own.

## The menu

The switch interrupt sets a flag, and the main loop opens the menu. (The interrupt handler only sets a flag, so it stays short.)

```
Main menu
├── 1. EDIT RTC
│   ├── 1. Time  ── 1.Hour  2.Min  3.Sec
│   ├── 2. Date  ── 1.Date  2.Month  3.Year
│   └── 3. Day   ── 0 SUN ... 6 SAT
└── 2. SCHEDULE
    ├── 1. ON time   ── 1.Hour  2.Min  3.Sec
    └── 2. OFF time  ── 1.Hour  2.Min  3.Sec
```

**Keys**

| Key | Action |
|---|---|
| `0` to `9` | Type a number |
| `=` | Confirm the value |
| `C` | Clear the entry while typing, or go back one level in a menu |

Values outside the allowed range show `Invalid Value` and are asked again. Default schedule: ON at 18:00:00, OFF at 06:00:00.

## The LCD display

```
Line 1:  16:29:10     TUE      time from position 0, weekday at the end
Line 2:  21/11/2026   OFF      date from position 0, light state at the end
```

The state shows `ON` when the street light is on, and `OFF` otherwise.

## Light sensing (LDR)

The LDR forms a voltage divider with a fixed resistor (10 kΩ to 3.3 V, LDR to ground). The 10-bit ADC (0 to 3.3 V) measures the divider voltage `V`, and the program derives the LDR resistance and an approximate lux value:

```
R_ldr = R_fixed * V / (3.3 - V)
lux   = 10 * (R_10lux / R_ldr) ^ (1 / gamma)       R_10lux = 12 kΩ, gamma = 0.7
```

- More light gives a lower LDR resistance and a **higher** lux.
- The threshold is `BRIGHT_LUX` in `main.c` (100 lux in this build). Above it, it counts as bright and the light stays off.
- The lux value is an **estimate**. A cheap LDR will not match a real lux meter, so calibrate the threshold on your board (show the lux on the LCD in room light and with the LDR covered, then choose a value between the two).

## Build and run

1. Open Keil µVision and create a project for the **LPC2148** with the startup file from your lab setup.
2. Add all `.c` files from this repository to the project, and tick **Create HEX File** in *Options for Target, Output*.
3. Check the pin map above against your board (in particular `LCD_EN`, the LED pin and the switch pin).
4. Build the project.
5. Load the `.hex` file onto the board with Flash Magic.
6. Reset the board. The LCD shows `Adaptive Street Light Control` and then the clock.

**Clock setup:** the project assumes a 12 MHz crystal with the PLL giving a 60 MHz CPU clock and a 15 MHz peripheral clock (PCLK). The RTC prescaler values (`PREINT = 456`, `PREFRAC = 25024`) are calculated for 15 MHz. If you use another PCLK, recalculate them:

```
PREINT  = (PCLK / 32768) - 1
PREFRAC = PCLK - ((PREINT + 1) * 32768)
```

## Simulation in Proteus

Proteus does not include the LPC2148, so the **LPC2124** (same ARM7 core, similar peripherals) can be used in the simulation.

- Set the chip's crystal frequency property to 12 MHz.
- Use `LM016L` (LCD), `KEYPAD-SMALLCALC` (keypad), `LDR`, a button and an LED.
- Give the button's pull-up resistor a real 3.3 V source, and make sure the LDR divider is wired as described above.
- In the simulator some pins may start in a non-GPIO function. If an LCD data line is not driven, clear `PINSEL0` and `PINSEL1` at the start of `main()` (this is not needed on the real board).

## Testing each module

Bring the system up in this order, one module at a time, so a fault is easy to locate:

1. LED (switch it on and off)
2. LCD (print text and numbers)
3. Keypad (show the pressed key on the LCD)
4. LDR (show the lux and check the dark/bright threshold)
5. RTC (the seconds must count in step with a stopwatch)
6. Switch interrupt (count the presses)
7. Menu (edit each field and watch it change on the idle screen)
8. Complete program

## Known limitations

- The **ON/OFF schedule is kept in RAM**, so it returns to the defaults after a reset (the LPC2148 has no EEPROM). Saving it would need flash or an external memory.
- **RTC timekeeping while powered off** needs the backup battery on VBAT *and* the RTC clocked from the 32.768 kHz crystal. With the RTC clocked from PCLK, it only counts while the board is powered.
- The lux value is **approximate** (see the LDR section).
- The LDR can be affected by the LED's own light. Mount it so that the LED does not shine on it, or the light can flicker around the threshold.
- A single LED stands in for the street light. A real lamp needs a driver stage (relay or MOSFET).

## Possible improvements

- Use two light thresholds (hysteresis) so the light does not flicker around the limit.
- Store the schedule in flash so it survives a reset.
- Add a buzzer or a status LED for menu feedback.
- Drive several street light outputs, or dim them using PWM.
- Log the ON/OFF events with a timestamp over the UART.

## Author

Chandana Pavitra
Embedded Systems· 2026
chandanapavitra0105@gmail.com



