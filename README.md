<div align="center">
  
# 🔐 Anti-Theft Locker System (Cyber-Vault)
**An industry-oriented Embedded Systems project with real-time authentication, tamper detection, and a stunning Cyberpunk Glassmorphism Web Dashboard.**

[![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://cplusplus.com/)
[![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)](https://www.espressif.com/)
[![HTML5](https://img.shields.io/badge/HTML5-E34F26?style=for-the-badge&logo=html5&logoColor=white)](https://html.spec.whatwg.org/)
[![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black)](https://developer.mozilla.org/en-US/docs/Web/JavaScript)
[![Chart.js](https://img.shields.io/badge/Chart.js-FF6384?style=for-the-badge&logo=chartdotjs&logoColor=white)](https://www.chartjs.org/)

</div>

---

## 📖 Overview
The **Anti-Theft Locker System** is a high-security access control project that utilizes Dual-Factor Authentication (RFID + Keypad PIN) powered by an ESP32 microcontroller. The system actively monitors for tampering and unauthorized access, triggering local alarms while mirroring all activity to a beautifully animated **Cyber-Vault Security Operations Dashboard**.

## 🛑 Problem Statement
Traditional lockers and mechanical safes lack active monitoring, making them susceptible to physical tampering, lock-picking, and brute-force attacks without anyone ever knowing. Furthermore, traditional systems offer zero auditability.

## 🏭 Industry Relevance
This system addresses critical security needs across various sectors:
- **Banking & Finance**: Protects safe deposit boxes and vaults.
- **Retail & Logistics**: Secures merchandise and delivery lockers.
- **Healthcare**: Safeguards pharmaceuticals and sensitive equipment.

---

## ✨ Features
- **Dual-Authentication Layer**: Unlock via MFRC522 RFID Card or 4x4 Membrane Keypad.
- **Tamper Detection**: Vibration sensors instantly detect physical attacks.
- **Intelligent Lockout System**: 3 consecutive failed PIN or RFID attempts triggers a siren and locks out inputs.
- **Web Serial Dashboard**: Real-time telemetry via JSON over USB to a "Cyber-Vault" dashboard.
- **Security Analytics**: Real-time Chart.js tracking of successful vs. failed access events.
- **Live Overrides**: Remote "Force Lock", "Force Unlock", and "Silence Alarm" via the dashboard.

---

## 🛠️ Components Used
| Component | Purpose |
| --- | --- |
| **ESP32 DevKit** | Central processing unit; handles logic, states, and serial comms. |
| **4x4 Keypad** | Manual PIN entry interface. |
| **MFRC522 RFID** | Contactless badge authentication. |
| **Servo Motor** | Physical locking mechanism (simulated deadbolt). |
| **16x2 I2C LCD** | Local hardware status display. |
| **Buzzer & LEDs** | Audible alarms and visual access indicators. |

---

## 🧠 Embedded Concepts Used
- **GPIO Manipulation**: Digital read/writes for sensors, LEDs, and buzzers.
- **PWM (Pulse Width Modulation)**: Utilizing ESP32's `ledcWrite` to precision-control the servo motor without blocking timers.
- **I2C & SPI Communication**: I2C for the 16x2 LCD display; SPI for the MFRC522 RFID Reader.
- **State Machine Logic**: Managing system states (LOCKED, UNLOCKED, ALARM, PROGRAMMING).
- **Serial JSON Telemetry**: Constructing robust data packets for external GUI parsing.

---

## 🏗️ Architecture
```mermaid
graph TD;
    User-->|PIN|Keypad;
    User-->|Badge|RFID;
    Keypad-->ESP32;
    RFID-->ESP32;
    ESP32-->|Compare Data|AuthEngine;
    AuthEngine-->|Pass|ServoUnlock;
    AuthEngine-->|Fail 3x|BuzzerAlarm;
    ESP32-->|JSON Telemetry|CyberVaultDashboard;
```

---

## 🔌 Circuit Connections

### ESP32 to Components
**4x4 Keypad:**
- R1-R4: `D13, D12, D14, D27`
- C1-C4: `D26, D25, D33, D32`

**LCD (I2C) & RFID (SPI):**
- LCD SDA/SCL: `D21 / D22`
- RFID SDA(SS)/RST: `D5 / D17` (SPI on `D23, D19, D18`)

**Actuators & LEDs:**
- Servo PWM: `D15`
- Buzzer: `D4`
- Green LED: `D2`
- Red LED: `D16`

---

## 📂 Folder Structure
```
Anti-Theft-Locker-Embedded-System/
│
├── src/                # Shared library code
├── arduino_code/       # Raw source code
├── dashboard/          # Cyber-Vault HTML/CSS/JS UI
├── simulation/         # Wokwi diagram.json and firmware
├── circuit_diagram/    # High-res wiring schematics
├── outputs/            # Serial monitor logs
├── screenshots/        # Project proof and execution shots
├── docs/               # System architecture documents
├── README.md           # You are here
└── .gitignore
```

---

## 🚀 Installation & How to Run

### 1. Real Hardware
1. Connect components according to the **Circuit Connections** table above.
2. Install the `LiquidCrystal_I2C`, `Keypad`, and `MFRC522` libraries in the Arduino IDE.
3. Select the `ESP32 Dev Module` board and upload `simulation/sketch.ino`.
4. Open the `dashboard/index.html` file in Chrome/Edge, click **Connect Web Serial**, and select your ESP32's COM port!

### 2. Virtual Simulation (Wokwi)
1. Go to [Wokwi ESP32](https://wokwi.com/projects/new/esp32).
2. Copy the contents of `simulation/sketch.ino` into Wokwi's code editor.
3. Copy the contents of `simulation/diagram.json` into Wokwi's diagram tab.
4. Add the `LiquidCrystal_I2C`, `Keypad`, and `MFRC522` libraries in the Library Manager.
5. Click Play!

---

## 🧪 Testing Strategy
| Input Condition | Expected Output | Status |
| --- | --- | --- |
| Enter Correct PIN (`1234#`) | LCD shows Access Granted, Servo turns 90°, Green LED ON. | ✅ Pass |
| Enter Wrong PIN | LCD shows Access Denied (Attempt X/3), Red LED blinks. | ✅ Pass |
| Enter Wrong PIN 3 Times | Siren sounds, Red LED flashes, Keypad locks out. | ✅ Pass |
| Dashboard "Force Unlock" | Servo opens, hardware LCD updates instantly. | ✅ Pass |

---

## 🔮 Future Improvements
1. **EEPROM Integration**: Store the Master PIN in non-volatile memory so it persists across power cycles.
2. **ESP32 Wi-Fi Integration**: Upgrade the Web Serial link to a WebSocket for true over-the-air monitoring.
3. **Fingerprint Module**: Add an R305 Fingerprint scanner for biometric 3FA.

---

## 🎓 Learning Outcomes
- Mastered advanced ESP32 state machines and non-blocking delays.
- Implemented full-stack embedded telemetry using Web Serial API.
- Explored advanced UX/UI styling (Cyberpunk Glassmorphism) to visualize hardware states.

---

## 👨‍💻 Author
Built as a comprehensive Embedded Systems course project to demonstrate proficiency in C++, hardware integration, and software-hardware bridging.
