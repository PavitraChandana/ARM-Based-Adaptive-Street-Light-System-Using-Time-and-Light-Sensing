<div align="center">

<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f2027,50:2c5364,100:f7b733&height=260&section=header&text=Adaptive%20Street%20Light&fontSize=46&fontColor=ffffff&fontAlignY=35&desc=Time%20%2B%20Darkness%20Based%20Control&descSize=20&descAlignY=72" width="100%" alt="Adaptive Street Light">

</div>

### 💡 *Light only when it is needed*

![C](https://img.shields.io/badge/Embedded%20C-00599C?style=for-the-badge&logo=c&logoColor=white)
![MCU](https://img.shields.io/badge/LPC2148-2E7D32?style=for-the-badge)
![Core](https://img.shields.io/badge/ARM7TDMI--S-E65100?style=for-the-badge)
![IDE](https://img.shields.io/badge/Keil%20µVision-6A1B9A?style=for-the-badge)

**[🎯 Overview](#-why-this-project)** • **[✨ Features](#-features)** • **[📸 Gallery](#-project-gallery)** • **[📌 Pins](#-pin-map)** • **[🚀 Run](#-build-and-run)** • **[👩‍💻 Author](#-author)**

<br>

<img src="LPC2148%20board.jpeg" alt="Figure 1" width="850">
<br>
<sub><b>Figure 1</b> · Vector LPC2148 ARM7 Development Board</sub>

</div>

> [!NOTE]
> Project brief: *Vector India – Adaptive Street Light Control Using Time and Environmental Illumination*

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 🎯 Why This Project

Fixed timers waste energy: sunset shifts through the year, and on a stormy afternoon the lights stay off when needed. This project checks **two conditions together**.

<div align="center">

### ⏰ Scheduled Time &nbsp; ➕ &nbsp; 🌙 Darkness &nbsp; 🟰 &nbsp; 💡 Light ON

</div>

> [!IMPORTANT]
> The light turns **ON only when both are true**.

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## ✨ Features

> ⏰ **Smart Scheduling**<br>ON/OFF times with seconds, including windows that cross midnight.

> 🌗 **Light Sensing**<br>LDR on the 10-bit ADC, converted to approximate lux.

> ⚡ **Interrupt-Driven Menu**<br>Opens any time using an external interrupt, without polling the switch.

> 🔢 **Keypad Editing**<br>Time, date, weekday and schedule, one field at a time.

> 🛡️ **Safe Input**<br>Rejects invalid values, handles leap years and fixes impossible RTC values at start-up.

> 🖥️ **Live Display**<br>Clock, weekday, date and light state on a 16x2 LCD.

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 🧩 System Block Diagram

<div align="center">

<img src="block-diagram.png"
     alt="Adaptive Street Light System Block Diagram"
     width="900">

<sub>Figure 2 · Overall system architecture and working flow</sub>

</div>

## 📸 Project Gallery

<div align="center">

### 🔌 Working Hardware Setup

<img src="image.png" alt="Figure 2" width="750">
<br>
<sub><b>Figure 3</b> · LPC2148 board wired with LCD and LDR module</sub>

<br><br>

### 📋 On-LCD Menu

<img src="Menu.jpeg" alt="Figure 3" width="600">
<br>
<sub><b>Figure 4</b> · Main menu on the 16x2 LCD</sub>

</div>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## ⚙️ How It Works

The system continuously checks the RTC time and surrounding light level. The street light turns ON only when the current time is within the user-configured schedule **and** the environment is dark.

| Step | Action |
|:---:|---|
| 1️⃣ | Initialise the LPC2148 peripherals: LCD, keypad, RTC, ADC, LED output and external interrupt (EINT0). |
| 2️⃣ | Check whether the menu switch has triggered the external-interrupt flag. |
| 3️⃣ | If requested, open the menu and let the user edit the time, date, weekday and ON/OFF schedule using the 4×4 keypad. |
| 4️⃣ | Read the current time from the RTC. |
| 5️⃣ | Convert the current time and the configured ON/OFF times into seconds since midnight. |
| 6️⃣ | Check whether the current time falls inside the configured schedule, including schedules that cross midnight. |
| 7️⃣ | Read the LDR voltage through the 10-bit ADC channel AD0.1 (P0.28). |
| 8️⃣ | Calculate the approximate LDR resistance and lux value, then compare the result with the darkness threshold. |
| 9️⃣ | Turn the active-low street-light LED ON only when the time is scheduled **and** the environment is dark; otherwise turn it OFF. |
| 🔟 | Refresh the LCD with the clock, date, weekday, lux estimate and light status, then repeat the monitoring cycle. |

### 🧠 Decision Rule

```c
if (InSchedule(h, m, s) && dark)   /* inside the window AND dark */
    lightsOn = 1;
else
    lightsOn = 0;
```

### 🌃 Midnight-Crossing Schedule

All times are compared as seconds since midnight.

```c
if (on < off)  inside = (now >= on && now < off);    /* e.g. 08:00 to 17:00 */
else           inside = (now >= on || now < off);    /* e.g. 18:00 to 06:00 */
```

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 🔧 Hardware

🧠 **LPC2148 board** — ARM7TDMI-S, 12 MHz crystal, PLL to 60 MHz<br>
🖥️ **16x2 LCD (HD44780)** — display in 8-bit mode<br>
🔢 **4x4 keypad** — menu navigation and value entry<br>
🌗 **LDR + fixed resistor** — ambient light sensing<br>
🔘 **Push button** — opens the menu by interrupt<br>
💡 **LED (active low)** — stands in for the street light<br>
🔋 **Coin cell** — RTC backup

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 📌 Pin Map

> ⚠️ These are the pins used in this build. Check them against your board and change them in the files named in the last column.

| Function | Pin | Where to Change |
|---|:---:|---|
| LCD data D0–D7 | `P0.8 – P0.15` | `lcd_defines.h` (`LCD_DATA`) |
| LCD RS | `P0.16` | `lcd_defines.h` (`LCD_RS`) |
| LCD RW | `P0.17` | `lcd_defines.h` (`LCD_RW`) |
| LCD EN | `P0.4` | `lcd_defines.h` (`LCD_EN`) |
| Keypad rows | `P1.16 – P1.19` | `kpm_defines.h` |
| Keypad columns | `P1.20 – P1.23` | `kpm_defines.h` |
| LDR (ADC channel 1, AD0.1) | `P0.28` | `ldr.c`, `adc.c` |
| Menu switch (EINT0, active low) | `P0.1` | `eint.c` |
| Street light LED (active low) | `P1.24` | `output.c` |

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 🧰 Software and Tools

<div align="center">

![C](https://img.shields.io/badge/Language-Embedded%20C-00599C?style=flat-square)
![Keil](https://img.shields.io/badge/IDE-Keil%20µVision-6A1B9A?style=flat-square)
![Flash](https://img.shields.io/badge/Programmer-Flash%20Magic-C62828?style=flat-square)
![Proteus](https://img.shields.io/badge/Simulator-Proteus%20(optional)-1565C0?style=flat-square)

</div>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 📂 Repository Structure

<details>
<summary><b>👉 Click to expand</b></summary>

```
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
└── README.md
```

Each peripheral has its own `.c` and `.h` pair, so a module can be tested on its own.

</details>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 📋 The Menu

The switch interrupt only sets a flag, keeping the handler short. The main loop then opens the menu.

```
Main menu
├── 1. EDIT RTC
│   ├── 1. Time  ── 1.Hour  2.Min    3.Sec
│   ├── 2. Date  ── 1.Date  2.Month  3.Year
│   └── 3. Day   ── 0 SUN ... 6 SAT
└── 2. SCHEDULE
    ├── 1. ON time   ── 1.Hour  2.Min  3.Sec
    └── 2. OFF time  ── 1.Hour  2.Min  3.Sec
```

### 🎹 Keys

| Key | Action |
|:---:|---|
| `0` – `9` | Type a number |
| `=` | Confirm the value |
| `C` | Clear the entry, go back one level, or exit from the main menu |

Values outside the allowed range show `Invalid Value` and are asked again.
**Default schedule:** ON at `18:00:00`, OFF at `06:00:00`.

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 🖥️ The LCD Display

```
┌────────────────────┐
│  16:29:10     TUE  │   ← time and weekday
│  21/11/2026   OFF  │   ← date and light state
└────────────────────┘
```

The state shows `ON` when the street light is on, and `OFF` otherwise.

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 🌗 Light Sensing (LDR)

The LDR forms a voltage divider with a fixed resistor (10 kΩ to 3.3 V, LDR to ground). The 10-bit ADC measures the divider voltage `V`, and the program derives the LDR resistance and an approximate lux value:

```
R_ldr = R_fixed * V / (3.3 - V)
lux   = 10 * (R_10lux / R_ldr) ^ (1 / gamma)       R_10lux = 12 kΩ, gamma = 0.7
```

- ☀️ More light gives a lower LDR resistance and a **higher** lux.
- 🎚️ The threshold is `BRIGHT_LUX` in `main.c` (100 lux). Above it, the light stays off.
- 📏 The lux value is an **estimate**. Calibrate by checking the lux in room light and with the LDR covered, then pick a value between the two.

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 🚀 Build and Run

1. Open Keil µVision and create a project for the **LPC2148** with the startup file from your lab setup.
2. Add all `.c` files and tick **Create HEX File** in *Options for Target → Output*.
3. Check the pin map against your board (especially `LCD_EN`, LED and switch pins).
4. Build the project.
5. Load the `.hex` file with Flash Magic.
6. Reset the board. The LCD shows `Adaptive Street Light Control`, then the clock.

### 🕒 Clock Setup

The project assumes a 12 MHz crystal, a 60 MHz CPU clock and a 15 MHz peripheral clock (PCLK). The RTC prescalers (`PREINT = 456`, `PREFRAC = 25024`) are calculated for 15 MHz. For another PCLK, recalculate:

```
PREINT  = (PCLK / 32768) - 1
PREFRAC = PCLK - ((PREINT + 1) * 32768)
```

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 🧪 Simulation in Proteus

<details>
<summary><b>👉 Click to expand</b></summary>

Proteus does not include the LPC2148, so use the **LPC2124** (same ARM7 core, similar peripherals).

- Set the chip's crystal frequency to 12 MHz.
- Use `LM016L` (LCD), `KEYPAD-SMALLCALC` (keypad), `LDR`, a button and an LED.
- Give the button's pull-up resistor a real 3.3 V source and wire the LDR divider as described above.
- If an LCD data line is not driven, clear `PINSEL0` and `PINSEL1` at the start of `main()` (not needed on the real board).

</details>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## ✅ Testing Each Module

<details>
<summary><b>👉 Click to expand</b></summary>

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

</details>

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## ⚠️ Known Limitations

- The **schedule is kept in RAM**, so it returns to defaults after reset (the LPC2148 has no EEPROM). Saving it would need flash or external memory.
- **RTC timekeeping while powered off** needs a backup battery on VBAT *and* the RTC clocked from the 32.768 kHz crystal. When clocked from PCLK, it only counts while powered.
- The lux value is **approximate**.
- The LED's own light can affect the LDR and cause flicker, so mount the LDR away from it.
- A single LED stands in for the street light. A real lamp needs a relay or MOSFET driver.

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 🔮 Possible Improvements

- [ ] Use two light thresholds (hysteresis) to prevent flicker
- [ ] Store the schedule in flash so it survives a reset
- [ ] Add a buzzer or status LED for menu feedback
- [ ] Drive several outputs, or dim them using PWM
- [ ] Log ON/OFF events with timestamps over UART

<img src="https://capsule-render.vercel.app/api?type=rect&color=0:2c5364,100:f7b733&height=3" width="100%" alt="">

## 👩‍💻 Author

<div align="center">

**Chandana Pavitra**
<br>
Embedded Systems · 2026

⭐ *If you found this project useful, give it a star!* ⭐

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f2027,50:2c5364,100:f7b733&height=120&section=footer" width="100%" alt="">

</div>
