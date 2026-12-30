<div align="center">

# 🦾 6-DOF Robotic Arm

**Hold-to-move 6-DOF robotic arm controlled over Serial via a Web Serial dashboard and Node.js bridge.**

[![Arduino](https://img.shields.io/badge/Arduino-Servo.h-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Node.js](https://img.shields.io/badge/Node.js-Express%20%7C%20Socket.IO-339933?logo=nodedotjs&logoColor=white)](https://nodejs.org/)
[![Web Serial API](https://img.shields.io/badge/Web%20Serial-9600%20baud-004a99)](https://developer.mozilla.org/en-US/docs/Web/API/Web_Serial_API)

</div>

A 6-Degree-of-Freedom (6-DOF) robotic arm powered by an Arduino firmware sketch (`Robo_Arm_Code.ino`) and a browser-based control dashboard (`index.html`) with an optional Node.js Express/Socket.IO serial server (`server.js`).

---

## Key Features & Specifications

| Specification | Value |
| --- | --- |
| **Degrees of Freedom** | 6 (Base, Shoulder, Elbow, Wrist Pitch, Wrist Roll, Gripper) |
| **Actuators** | 6× RC Servos via Arduino `Servo.h` |
| **Controller** | Arduino (`COM3`, 9600 baud) <!-- TODO: Specify exact Arduino board model (e.g., Uno / Mega) --> |
| **Power Supply** | <!-- TODO: Add external servo power supply voltage/current specs --> |
| **Control Interface** | Web Serial API (`navigator.serial`) & Node.js (`express`, `socket.io`, `serialport`) |
| **Speed Control** | 1–100% slider mapped to `100ms–5ms` step delay |
| **Reach / Payload** | <!-- TODO: Add measured reach and payload capacity --> |

---

## System Architecture

```mermaid
flowchart LR
    UI["Web Dashboard (index.html)<br/>Hold-to-Move & Speed Slider"] -->|"Web Serial API (9600 baud)"| MCU["Arduino<br/>(Robo_Arm_Code.ino)"]
    UI -.->|"Static Host (Port 3000)"| Node["Node.js Server (server.js)<br/>Express + Socket.IO + SerialPort"]
    Node -.->|"COM3 (9600 baud)"| MCU
    MCU -->|"Pin 3"| J1["Base Servo (0°–180°)"]
    MCU -->|"Pin 5"| J2["Shoulder Servo (10°–170°)"]
    MCU -->|"Pin 6"| J3["Elbow Servo (10°–170°)"]
    MCU -->|"Pin 9"| J4["Wrist Pitch Servo (10°–170°)"]
    MCU -->|"Pin 10"| J5["Wrist Roll Servo (0°–180°)"]
    MCU -->|"Pin 11"| J6["Gripper Servo (10°–90°)"]
```

---

## Bill of Materials (BOM) & Pinout

### Hardware BOM
<!-- TODO: Add exact servo models, Arduino board model, power supply, and frame/3D-printed parts -->
- 1× Arduino microcontroller board
- 6× RC Servo motors
- USB cable for Serial communication (`9600` baud)
- <!-- TODO: External 5V/6V power supply and wiring details -->

### Wiring / Pinout & Serial Commands

| Joint | Arduino Pin | Home Angle | Min–Max Limits | Serial Commands (+ / -) |
| --- | :---: | :---: | :---: | --- |
| **Base** | `3` | `90°` | `0° – 180°` | `D` (Left) / `C` (Right) |
| **Shoulder** | `5` | `90°` | `10° – 170°` | `A` (Up) / `B` (Down) |
| **Elbow** | `6` | `90°` | `10° – 170°` | `w` (Up) / `s` (Down) |
| **Wrist Pitch** | `9` | `90°` | `10° – 170°` | `u` (Up) / `j` (Down) |
| **Wrist Roll** | `10` | `90°` | `0° – 180°` | `e` (Left) / `r` (Right) |
| **Gripper** | `11` | `20°` | `10° – 90°` | `o` (Open, `-1°`) / `c` (Close, `+1°`) |
| **Stop / Speed** | — | — | `1–100%` | `f` (Stop) / `V<1..100>` (Speed) |

---

## Repository Structure

```text
6DOF-Robotic-Arm/
├── .gitignore
├── LICENSE
├── README.md
├── firmware/
│   └── Robo_Arm_Code/
│       └── Robo_Arm_Code.ino
└── web/
    ├── index.html
    ├── package.json
    ├── package-lock.json
    └── server.js
```

---

## Setup & Usage

### 1. Flash the Arduino Firmware
1. Open `firmware/Robo_Arm_Code/Robo_Arm_Code.ino` in the **Arduino IDE**.
2. Select your Arduino board and COM port under **Tools**.
3. Click **Upload**. On boot, all 6 servos move to their home positions (`90°`, gripper at `20°`).

### 2. Run the Control Dashboard

#### Option A: Direct Web Serial (Recommended)
1. Open `web/index.html` in a Web Serial-compatible browser (Chrome or Edge).
2. Click **Connect to Arduino** and select your Arduino COM port (`9600` baud).
3. Press and hold any joint button to move; release to send `f` (stop). Use the **MOVEMENT SPEED** slider (`1–100%`) to adjust step delay.

#### Option B: Serve via Node.js
> Note: `web/index.html` currently communicates directly with the Arduino via the Web Serial API rather than emitting Socket.IO `'move'` events to `web/server.js`.

1. Install dependencies:
   ```bash
   cd web
   npm install
   ```
2. Update the COM port in `web/server.js` if needed (defaults to `'COM3'`).
3. Start the server:
   ```bash
   node server.js
   ```
4. Open `http://localhost:3000` in your browser.

---

## Media & Demo

<!-- TODO: Add demo GIF and build photos in ./assets/ -->
