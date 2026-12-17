<div align="center">

# 💡 Adaptive Street Light Control
### Using Time and Environmental Illumination

A smart street light that switches ON only when it is **scheduled* and *dark.

![Language](https://img.shields.io/badge/Language-Embedded%20C-blue?style=for-the-badge&logo=c)
![MCU](https://img.shields.io/badge/MCU-LPC2148-green?style=for-the-badge)
![Core](https://img.shields.io/badge/Core-ARM7TDMI--S-orange?style=for-the-badge)
![IDE](https://img.shields.io/badge/IDE-Keil%20µVision-purple?style=for-the-badge)

<br>

<img src="images/lpc2148-board.jpeg" alt="Vector LPC2148 ARM7 development board" width="850">

📘 Project brief: Vector India – Adaptive Street Light Control Using Time and Environmental Illumination

</div>

---

## 📑 Table of Contents

| | | |
|---|---|---|
| [🎯 Why This Project](#-why-this-project) | [✨ Features](#-features) | [📸 Gallery](#-project-gallery) |
| [⚙️ How It Works](#️-how-it-works) | [🔧 Hardware](#-hardware) | [📌 Pin Map](#-pin-map) |
| [🧰 Software](#-software-and-tools) | [📂 Structure](#-repository-structure) | [📋 Menu](#-the-menu) |
| [🖥️ LCD Display](#️-the-lcd-display) | [🌗 Light Sensing](#-light-sensing-ldr) | [🚀 Build and Run](#-build-and-run) |
| [🧪 Simulation](#-simulation-in-proteus) | [✅ Testing](#-testing-each-module) | [⚠️ Limitations](#️-known-limitations) |
| [🔮 Improvements](#-possible-improvements) | [👩‍💻 Author](#-author) | |

---

## 🎯 Why This Project

Most street lights run on a fixed timer or a manual switch. A fixed timer wastes energy: sunset moves through the year, and on a dark, stormy afternoon the lights stay off when they are needed.

This project uses *two conditions together*:

| Condition | Source | Requirement |
|:---:|:---:|---|
| ⏰ *Time* | Real-time clock | Inside the ON–OFF window |
| 🌙 *Darkness* | LDR sensor | Ambient light below the threshold |

> 💡 The light turns *ON only when both are true*, which saves energy and improves reliability.

---

## ✨ Features

- ⏰ *RTC scheduling* with ON and OFF time (hours, minutes *and seconds), including windows that **cross midnight* (for example 18:00:00 to 06:00:00).
- 🌗 *Ambient light sensing* with an LDR on the 10-bit ADC, converted to an approximate *lux* value.
- ⚡ *Interrupt-driven menu*: a switch on an external interrupt opens it at any moment, with no polling of the switch in the main loop.
- 🔢 *On-device editing with a 4x4 keypad*, one field at a time:
  - Time: hour, minute, second
  - Date: date, month, year
  - Weekday
  - Schedule: ON and OFF time
- 🛡️ *Input validation: out-of-range values are rejected, days per month and **leap years* are handled, and the date is corrected if a month or year change makes it invalid.
- 🖥️ *16x2 LCD* showing the clock, weekday, date and street light state.
- 🔒 *Start-up safety*: impossible RTC values (for example after power loss) are detected and replaced with valid ones.

---

## 📸 Project Gallery

<div align="center">

### 🔌 Working Hardware Setup
<img src="image.png" alt="LPC2148 board wired with LCD and LDR module" width="750">

LPC2148 board connected to the LCD and LDR module

<br>

### 📋 On-Device Menu
<img src="LPC2148 board.jpeg" alt="LCD showing Edit RTC and Schedule menu" width="600">

### 📋 On-LCD Menu
<img src="Menu.jpeg" alt="LCD showing Edit RTC and Schedule menu" width="600">

Main menu on the 16x2 LCD

</div>

---

## ⚙️ How It Works

| Step | Action |
|:---:|---|
| 1️⃣ | Initialise LCD, keypad, LED, RTC, ADC and EINT0 |
| 2️⃣ | If the menu switch was pressed, open the menu, then show the schedule |
| 3️⃣ | Read the current time from the RTC |
| 4️⃣ | Read the LDR and compute lux |
| 5️⃣ | Turn the light ON if inside the schedule *and* dark, otherwise OFF |
| 6️⃣ | Update the LCD and repeat from step 2 |

### 🧠 Decision Rule

c
if (InSchedule(h, m, s) && dark)   /* inside the window AND dark */
    lightsOn = 1;
else
    lightsOn = 0;


### 🌃 Midnight-Crossing Schedule

All times are compared as seconds since midnight.

c
if (on < off)  inside = (now >= on && now < off);    /* e.g. 08:00 to 17:00 */
else           inside = (now >= on || now < off);    /* e.g. 18:00 to 06:00 */


---

## 🔧 Hardware

| Part | Purpose |
|---|---|
| 🧠 LPC2148 development board | Microcontroller (ARM7TDMI-S, 12 MHz crystal, PLL to 60 MHz) |
| 🖥️ 16x2 character LCD (HD44780) | Display, 8-bit mode |
| 🔢 4x4 matrix keypad | Menu navigation and value entry |
| 🌗 LDR with a fixed resistor | Ambient light sensing on an ADC channel |
| 🔘 Push button | External interrupt that opens the menu |
| 💡 LED (active low) | Stands in for the street light |
| 🔋 Coin cell (RTC backup) | Keeps the RTC registers when main supply is off |

---

## 📌 Pin Map

> ⚠️ These are the pins used in this build. Check them against your board and change them in the files named in the last column.

| Function | Pin | Where to Change |
|---|:---:|---|
| LCD data D0–D7 | P0.8 – P0.15 | lcd_defines.h (LCD_DATA) |
| LCD RS | P0.16 | lcd_defines.h (LCD_RS) |
| LCD RW | P0.17 | lcd_defines.h (LCD_RW) |
| LCD EN | P0.4 | lcd_defines.h (LCD_EN) |
| Keypad rows | P1.16 – P1.19 | kpm_defines.h |
| Keypad columns | P1.20 – P1.23 | kpm_defines.h |
| LDR (ADC channel 1, AD0.1) | P0.28 | ldr.c, adc.c |
| Menu switch (EINT0, active low) | P0.1 | eint.c |
| Street light LED (active low) | P1.24 | output.c |

---

## 🧰 Software and Tools

| Tool | Use |
|---|---|
| *Embedded C* | Programming language |
| *Keil µVision* | IDE and ARM compiler |
| *Flash Magic* | Serial ISP programmer for the .hex file |
| *Proteus* | Simulator (optional) |

---

## 📂 Repository Structure


.
├── main.c                Main loop: schedule logic, light decision, LCD display
├── menu.c / menu.h       Interrupt-opened menu: time, date, day and schedule
├── rtc.c / rtc.h         Real-time clock driver
├── ldr.c / ldr.h         LDR reading, voltage to resistance to lux
├── adc.c / adc.h         ADC driver (+ adc_defines.h)
├── output.c / output.h   Street light LED control
├── eint.c / eint.h       External interrupt (menu switch)
├── kpm.c / kpm.h         4x4 keypad driver (+ kpm_defines.h)
├── lcd.c / lcd.h         16x2 LCD driver (+ lcd_defines.h)
├── delay.c / delay.h     Delay functions
├── defines.h             Bit-manipulation macros
├── types.h               Fixed-size type names (u8, u16, u32, s8, f32)
├── images/               README photos
└── README.md


Each peripheral has its own .c and .h pair, so a module can be tested on its own.

---

## 📋 The Menu

The switch interrupt only sets a flag, keeping the handler short. The main loop then opens the menu.


Main menu
├── 1. EDIT RTC
│   ├── 1. Time  ── 1.Hour  2.Min    3.Sec
│   ├── 2. Date  ── 1.Date  2.Month  3.Year
│   └── 3. Day   ── 0 SUN ... 6 SAT
└── 2. SCHEDULE
    ├── 1. ON time   ── 1.Hour  2.Min  3.Sec
    └── 2. OFF time  ── 1.Hour  2.Min  3.Sec


### 🎹 Keys

| Key | Action |
|:---:|---|
| 0 – 9 | Type a number |
| = | Confirm the value |
| C | Clear the entry, go back one level, or exit from the main menu |

Values outside the allowed range show Invalid Value and are asked again.
*Default schedule:* ON at 18:00:00, OFF at 06:00:00.

---

## 🖥️ The LCD Display


┌────────────────────┐
│  16:29:10     TUE  │   ← time and weekday
│  21/11/2026   OFF  │   ← date and light state
└────────────────────┘


The state shows ON when the street light is on, and OFF otherwise.

---

## 🌗 Light Sensing (LDR)

The LDR forms a voltage divider with a fixed resistor (10 kΩ to 3.3 V, LDR to ground). The 10-bit ADC measures the divider voltage V, and the program derives the LDR resistance and an approximate lux value:


R_ldr = R_fixed * V / (3.3 - V)
lux   = 10 * (R_10lux / R_ldr) ^ (1 / gamma)       R_10lux = 12 kΩ, gamma = 0.7


- ☀️ More light gives a lower LDR resistance and a *higher* lux.
- 🎚️ The threshold is BRIGHT_LUX in main.c (100 lux). Above it, the light stays off.
- 📏 The lux value is an *estimate*. Calibrate by checking the lux in room light and with the LDR covered, then pick a value between the two.

---

## 🚀 Build and Run

1. Open Keil µVision and create a project for the *LPC2148* with the startup file from your lab setup.
2. Add all .c files and tick *Create HEX File* in Options for Target → Output.
3. Check the pin map against your board (especially LCD_EN, LED and switch pins).
4. Build the project.
5. Load the .hex file with Flash Magic.
6. Reset the board. The LCD shows Adaptive Street Light Control, then the clock.

### 🕒 Clock Setup

The project assumes a 12 MHz crystal, a 60 MHz CPU clock and a 15 MHz peripheral clock (PCLK). The RTC prescalers (PREINT = 456, PREFRAC = 25024) are calculated for 15 MHz. For another PCLK, recalculate:


PREINT  = (PCLK / 32768) - 1
PREFRAC = PCLK - ((PREINT + 1) * 32768)


---

## 🧪 Simulation in Proteus

Proteus does not include the LPC2148, so use the *LPC2124* (same ARM7 core, similar peripherals).

- Set the chip's crystal frequency to 12 MHz.
- Use LM016L (LCD), KEYPAD-SMALLCALC (keypad), LDR, a button and an LED.
- Give the button's pull-up resistor a real 3.3 V source and wire the LDR divider as described above.
- If an LCD data line is not driven, clear PINSEL0 and PINSEL1 at the start of main() (not needed on the real board).

---

## ✅ Testing Each Module

Bring the system up one module at a time, so faults are easy to locate:

| Order | Module | Check |
|:---:|---|---|
| 1 | LED | Switch it on and off |
| 2 | LCD | Print text and numbers |
| 3 | Keypad | Show the pressed key on the LCD |
| 4 | LDR | Show lux and check the dark/bright threshold |
| 5 | RTC | Seconds count in step with a stopwatch |
| 6 | Switch interrupt | Count the presses |
| 7 | Menu | Edit each field and watch the idle screen |
| 8 | Complete program | Run everything together |

---

## ⚠️ Known Limitations

- The *schedule is kept in RAM*, so it returns to defaults after reset (the LPC2148 has no EEPROM). Saving it would need flash or external memory.
- *RTC timekeeping while powered off* needs a backup battery on VBAT and the RTC clocked from the 32.768 kHz crystal. When clocked from PCLK, it only counts while powered.
- The lux value is *approximate*.
- The LED's own light can affect the LDR and cause flicker, so mount the LDR away from it.
- A single LED stands in for the street light. A real lamp needs a relay or MOSFET driver.

---

## 🔮 Possible Improvements

- [ ] Use two light thresholds (hysteresis) to prevent flicker
- [ ] Store the schedule in flash so it survives a reset
- [ ] Add a buzzer or status LED for menu feedback
- [ ] Drive several outputs, or dim them using PWM
- [ ] Log ON/OFF events with timestamps over UART

---

## 👩‍💻 Author

<div align="center">

*Chandana Pavitra*
<br>
Embedded Systems · 2026

⭐ If you found this project useful, give it a star! ⭐

</div>
