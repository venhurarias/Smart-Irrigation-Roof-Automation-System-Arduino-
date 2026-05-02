# Smart Irrigation & Roof Automation System (Arduino)

An Arduino-based **smart agriculture system** that automates irrigation and roof control based on **soil moisture, rain detection, and time scheduling**.

---

## 🚀 Features

- 🌧 Rain detection (auto close roof)
- 🌱 Soil moisture monitoring
- 💧 Automatic irrigation (solenoid valve)
- ⏰ Time-based roof control
- 🔁 Motorized roof (open/close)
- 📟 LCD display (16x2 I2C)
- 🔢 Keypad configuration (4x4)
- 💾 EEPROM storage for settings
- ⏱ Non-blocking timing using Chrono
- 🕒 Real-time clock (RTC DS3231)

---

## 🧰 Hardware Requirements

- Arduino (Uno / Mega / compatible)
- RTC DS3231 module
- 16x2 LCD with I2C
- Soil moisture sensor
- Rain sensor
- Solenoid valve
- Motor driver (for roof control)
- 4x4 Keypad
- EEPROM (built-in)
- Power supply

---

## 🔌 Pin Configuration

| Component        | Pin |
|------------------|-----|
| Soil Sensor      | A2  |
| Rain Sensor      | A3  |
| Solenoid Valve   | 2   |
| Motor A          | 3   |
| Motor B          | 4   |
| Keypad Rows      | 5,6,7,8 |
| Keypad Columns   | 9,10,11,12 |

---

## ⚙️ System Behavior

### 🌧 Rain Detection
- If rain is detected → roof automatically closes

### ⏰ Time-Based Control
- Roof closes between:
  - `minTimeClose` → start minute
  - `maxTimeClose` → end minute

### 🌱 Soil Moisture Control
- If soil moisture < threshold:
  - Valve turns ON (watering starts)
- If soil moisture ≥ threshold:
  - Valve turns OFF

---

## 🔢 Keypad Configuration

| Key | Function |
|-----|--------|
| A   | Set minimum soil moisture |
| B   | Set start time (close roof) |
| C   | Set end time (open roof) |
| D   | Set valve delay |
| *   | Save value |
| #   | Clear input |

---

## 💾 EEPROM Storage

| Setting              | Address |
|----------------------|--------|
| Soil Moisture Min    | 10     |
| Start Time           | 20     |
| End Time             | 30     |
| Valve Delay          | 40     |

---

## 🖥 LCD Display

Displays:

- Current time (RTC)
- Soil moisture percentage
- System status

Example:
