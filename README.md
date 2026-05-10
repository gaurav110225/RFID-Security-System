# 🔐 SMART RFID SECURITY SYSTEM USING ESP32

## 📌 Project Overview

This project is an ESP32-based RFID Security System designed for secure access control using the RC522 RFID module. The system verifies RFID cards and provides access only to authorized users.

The project includes:

* RFID card authentication
* LCD status display
* Green and Red LED indication
* Buzzer alert system
* Real-time UID verification

---

# 🛠 Components Used

* ESP32 Development Board
* RFID RC522 Module
* 16x2 LCD with I2C Module
* Green LED
* Red LED
* Buzzer
* 220Ω Resistors
* Jumper Wires

---

# 🔌 Pin Connections

## 📡 RFID RC522 → ESP32

| RC522 Pin | ESP32 Pin |
| --------- | --------- |
| SDA (SS)  | GPIO 5    |
| SCK       | GPIO 18   |
| MOSI      | GPIO 23   |
| MISO      | GPIO 19   |
| RST       | GPIO 27   |
| 3.3V      | 3.3V      |
| GND       | GND       |

⚠️ RC522 module should be powered only with 3.3V.

---

## 📟 LCD I2C → ESP32

| LCD Pin | ESP32 Pin |
| ------- | --------- |
| VCC     | 5V        |
| GND     | GND       |
| SDA     | GPIO 21   |
| SCL     | GPIO 22   |

---

## 💚 Green LED → ESP32

| Green LED    | ESP32               |
| ------------ | ------------------- |
| Positive (+) | GPIO 2              |
| Negative (-) | 220Ω Resistor → GND |

---

## 🔴 Red LED → ESP32

| Red LED      | ESP32               |
| ------------ | ------------------- |
| Positive (+) | GPIO 4              |
| Negative (-) | 220Ω Resistor → GND |

---

## 🔔 Buzzer → ESP32

| Buzzer       | ESP32   |
| ------------ | ------- |
| Positive (+) | GPIO 15 |
| Negative (-) | GND     |

---

# ⚙️ Working Principle

## ✅ System Startup

When the ESP32 powers ON, the LCD displays:

```text
SMART RFID
Security System
```

This indicates that:

* ESP32 is initialized
* RFID module is active
* LCD is working properly

---

## ⏳ Startup Delay

```cpp
delay(3000);
```

* Delay Time = 3 seconds
* Used for startup screen display

---

## 📡 Scan Mode

After startup, LCD displays:

```text
Scan Card...
```

The system continuously waits for an RFID card.

---

## ✅ Authorized RFID Card

If the scanned RFID UID matches the stored UID:

```text
63 9F 54 13
```

then access is granted.

### LCD Output

```text
WELCOME
Access Granted
```

### System Response

* Green LED turns ON
* Buzzer gives single beep
* Access confirmation displayed

---

## ❌ Unauthorized RFID Card

If the UID does not match:

### LCD Output

```text
ACCESS DENIED
Invalid Card
```

### System Response

* Red LED turns ON
* Buzzer gives 3 alert beeps
* Access denied warning displayed

---

## 🔁 Ready for Next Scan

After card verification, LCD displays:

```text
Scan Again
```

The system becomes ready for the next RFID card.

---



# 📌 RFID Working Logic

Every RFID card contains a unique UID (Unique Identification Number).

Example:

```text
63 9F 54 13
```

The system compares the scanned UID with the stored valid UID in the code.

If matched → Access Granted
If not matched → Access Denied

---

# 📟 Serial Monitor Output

The scanned RFID UID is displayed in the Serial Monitor.

Example:

```text
UID: 63 9F 54 13
```

Useful for:

* Debugging
* Adding new RFID cards
* Monitoring card detection

---

# 🚀 Features

* RFID Based Authentication
* Secure Access Control
* LCD Status Monitoring
* Audio & Visual Alert System
* Real-Time RFID Detection
* Invalid Card Warning
* ESP32 Based Embedded Security System

---

# 📚 Applications

* Door Access Control
* Attendance Systems
* Smart Security Systems
* Office Entry Systems
* Restricted Area Access
* IoT Security Projects

---

# 🧑‍💻 Developed Using

* ESP32
* Arduino IDE
* MFRC522 Library
* LiquidCrystal_I2C Library

---

