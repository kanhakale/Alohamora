# Alohomora: Magical ESP32 Smart Lock
> **An Engineering Project: Local IoT Server with Fail-Safe Security**

**Alohomora** is a custom IoT security solution that transforms a standard door lock into a "magical" gateway. Using an **ESP32**, a high-torque servo, and a bespoke Harry Potter-themed web interface, this project demonstrates the integration of embedded systems, web serving, and fail-safe engineering.

---

## Key Features

* **Direct-Access Web Server** No cloud dependency or latency. The ESP32 acts as its own host, serving a mobile-optimized dashboard via local IP.
* **Harry Potter Themed UI** A custom interface featuring parchment aesthetics, **IM Fell English SC** typography, and **Celestial Teal** styling.
* **Password Authentication** A case-sensitive, session-persistent password gate to prevent unauthorized access.
* **Stupefy Deadlock** A security protocol that "stuns" the system for **60 seconds**, freezing the lock and disabling all commands.
* **Network Fail-Safe** An emergency "Fail-Open" protocol. If WiFi is lost for >15s, the system unlocks to prevent physical lockout.

---

## Hardware Stack

| Component | Specification | Purpose |
| :--- | :--- | :--- |
| **Microcontroller** | ESP32 (DevKit V1) | Brain & Web Server |
| **Actuator** | MG996R / SG90 Servo | Physical Locking Mechanism |
| **Power Source** | 12V AC-to-DC Adapter | Primary Power Input |
| **Regulation** | Legacy Arduino Uno Chassis | Steps 12V down to 5V via onboard Regulator |

---

## Power Architecture & Circuitry

To bridge the gap between the 12V AC/DC adapter and the 3.3V/5V requirements of the project, a legacy Arduino Uno board was utilized as a dedicated power distribution hub. 

1. **Input:** 12V DC is fed into the Arduino's barrel jack.
2. **Regulation:** The Arduino's onboard linear regulator steps the voltage down to a stable 5V.
3. **Distribution:** * **Servo:** Connected directly to the Arduino's 5V/GND pins to handle high-current draw.
   * **ESP32:** Powered via the 5V output into the `Vin` pin.

> **⚠️ Engineering Note:** Using a linear regulator to drop 7V (12V to 5V) generates significant waste heat. Intermittent "Ghost Resets" observed during testing were mitigated by optimizing the duty cycle of the servo.

---

## Media Gallery

### **User Interface**
![Ministry Dashboard](assets/ui.jpg)
*The password-protected 'Ministry of Doors' parchment interface.*

### **Hardware Assembly**
![Final Hardware Build](assets/hardware_setup.jpg)
*The ESP32 integrated with the legacy Arduino power hub and servo assembly.*

---

## Project Structure

```bash
Alohomora-Lock/
├── src/
│   └── Alohomora_ESP32.ino    # Core Logic & Web Server
├── assets/
│   ├── ui_screenshot.png      # Screenshot of the web dashboard
│   ├── hardware_setup.jpg     # Photo of the final build
│   └── wiring_diagram.png     # Schematic diagram
└── README.md                  # Project Documentation