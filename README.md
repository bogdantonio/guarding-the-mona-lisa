# Guarding the Mona Lisa

##### A Design with Microprocessors (DMP) Laboratory Project

## Overview

The *Mona Lisa*, displayed at the Louvre Museum in Paris, attracts thousands of visitors who come to admire and photograph one of the world's most famous paintings. With so many people passing by every day, protecting such a valuable piece of art requires a reliable security system.

This project simulates such a system with two microcontrollers that talk to each other over I2C:

- **Arduino Nano (security unit):** reads the sensors next to the painting, runs the security logic and sounds the buzzer.
- **ESP32 (response station):** receives the status reports from the Nano and carries out the emergency response: it closes the gate, signals the emergency with an RGB LED and publishes the status on a web page over its own Wi-Fi network.

## Hardware

### Arduino Nano

| Component | Pin | Role |
|---|---|---|
| IR sensor (warning) | `4` | Detects a visitor approaching the painting |
| IR sensor (missing) | `5` | Detects whether the painting is still in place |
| PN532 NFC module | I2C | Reads the guard's keycard |
| RGB LED | `A0`, `A1`, `A2` | Visual warning indicator |
| Buzzer | `7` | Audible alarm |
| DHT11 | `9` | Temperature and humidity sensor |

### ESP32

| Component | Pin | Role |
|---|---|---|
| RGB LED | `18` (R), `17` (G), `16` (B) | Shows the type of emergency |
| Servo motor | `15` | Closes the museum gate (lockdown) |
| I2C | Slave, address `9` | Receives status reports from the Nano |
| Wi-Fi | Access point | Hosts the status web page |

## What the Arduino Nano Does

### 1. Proximity Detection (Warning Zone)

When a visitor comes too close to the painting, the warning IR sensor detects their presence:

- The Nano's RGB LED turns **red**.
- A **10-second countdown** starts, driven by a 1-second Timer1 interrupt.
- The remaining time is printed on the Nano's serial monitor.
- When the visitor leaves, the LED turns off.

### 2. Guard Authentication

A security guard can scan an authorized NFC keycard (UID `14 86 AB 05`):

- Scanning the keycard **resets the countdown** back to 10 seconds.
- The keycard **only resets the countdown**. It cannot cancel the alarm once the police have been called.
- If the countdown reaches 0 before the guard scans the keycard, the system escalates and calls the police.

### 3. Painting Removal Detection

A separate IR sensor monitors the painting itself. If the painting is detected as missing, the police are called **immediately**, without waiting for the countdown.

### 4. Calling the Police

The police are called in two cases:

1. The countdown reaches 0 without a valid keycard scan.
2. The painting is detected as missing.

When this happens:

- The buzzer turns on.
- The Nano sends `STOLEN` to the ESP32.
- The alarm is **latched**: neither the keycard nor the sensors can clear it. It stays active until the Nano is reset.

### 5. Environmental Monitoring

A DHT11 sensor monitors the conditions around the painting, since heat and humidity can damage it:

- Humidity above **53 %** is reported as `HUMID`.
- Temperature above **20 °C** is reported as `HOT`.

These conditions do not trigger the buzzer or the police call. They are only reported to the ESP32.

### 6. Reporting to the ESP32

On every pass of its main loop, the Nano sends one status line over I2C to address `9`. Only the highest-priority status is sent:

| Message | Meaning | Priority |
|---|---|---|
| `STOLEN` | Police called (countdown expired or painting missing) | Highest |
| `HOT` | Temperature above threshold | Medium |
| `HUMID` | Humidity above threshold | Low |
| `SAFE` | Everything is normal | Default |

## What the ESP32 Does

### 1. Receiving Reports

The ESP32 is an I2C slave at address `9`. An interrupt handler collects incoming characters until it sees a newline, and the main loop then processes the complete report. The latest report always replaces the previous one, and only one emergency type is active at a time.

### 2. Emergency Response

| Report | Gate (servo) | RGB LED | Web page |
|---|---|---|---|
| `STOLEN` | Closes (moves to 90°) | Flashes **red and blue**, like police lights | "Stolen" page |
| `HOT` | Unchanged | Flashes **red, orange and yellow**, like fire | "Hot" page |
| `HUMID` | Unchanged | Solid **cyan**, like water | "Humid" page |
| `SAFE` | Unchanged | Off | Welcome page |

At startup the servo is at 0° (gate open) and the LED is off.

### 3. Wi-Fi Access Point and Web Server

The ESP32 creates its own Wi-Fi network (access point) and runs an HTTP server on it. Any device connected to that network can open the ESP32's address in a browser and see the current state of the museum. The page returned depends on the last report received:

- **Stolen page:** the painting is missing or the guard did not authenticate in time, and the police have been called.
- **Hot page:** the temperature around the painting is too high.
- **Humid page:** the humidity around the painting is too high.
- **Welcome page:** everything is normal.

The access point's name, password and port are defined in `esp_utils.h`. The ESP32 prints the address and port on its serial monitor at startup, and logs each client that connects and disconnects.