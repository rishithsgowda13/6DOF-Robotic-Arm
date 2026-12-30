# 6-DOF Robotic Arm

Hold-to-move 6-DOF robotic arm controlled over USB Serial from a browser dashboard (`web/index.html`) running Arduino firmware (`firmware/Robo_Arm_Code/Robo_Arm_Code.ino`).

## Hardware and Pinout

- Microcontroller: Arduino (exact board model not specified in repo)
- Actuators: 6 RC servos driven by `Servo.h` at 9600 baud

| Joint | Arduino Pin | Home Angle | Limits | Serial Commands (+ / -) |
| --- | --- | --- | --- | --- |
| Base | 3 | 90 deg | 0 to 180 deg | `D` / `C` |
| Shoulder | 5 | 90 deg | 10 to 170 deg | `A` / `B` |
| Elbow | 6 | 90 deg | 10 to 170 deg | `w` / `s` |
| Wrist Pitch | 9 | 90 deg | 10 to 170 deg | `u` / `j` |
| Wrist Roll | 10 | 90 deg | 0 to 180 deg | `e` / `r` |
| Gripper | 11 | 20 deg | 10 to 90 deg | `o` (-1 deg) / `c` (+1 deg) |
| Stop / Speed | - | 52 ms step delay | 1 to 100% | `f` (stop) / `V<1-100>\n` |

## Features

Live hardware features:
- Direct Web Serial connection (`navigator.serial`, 9600 baud) from Chrome or Edge.
- Hold-to-move joint jogging (`1 deg` per `stepDelay` interval, constrained to per-joint limits).
- Speed slider (`1-100%`, default `50%`) mapped to `100 ms - 5 ms` step delay.

Optional or unused components:
- `web/server.js` serves `web/index.html` over HTTP and provides an optional Socket.IO `move` relay when `ENABLE_SERIAL_BRIDGE=true`. `web/index.html` uses Web Serial directly and does not emit Socket.IO events.
- No inverse kinematics, angle feedback, or preset pose sequences are implemented.

## Architecture

```mermaid
flowchart LR
    UI["web/index.html (Web Serial API, 9600 baud)"] --> MCU["Arduino (Robo_Arm_Code.ino)"]
    MCU --> J1["Pin 3: Base"]
    MCU --> J2["Pin 5: Shoulder"]
    MCU --> J3["Pin 6: Elbow"]
    MCU --> J4["Pin 9: Wrist Pitch"]
    MCU --> J5["Pin 10: Wrist Roll"]
    MCU --> J6["Pin 11: Gripper"]
```

## Project Structure

- `firmware/Robo_Arm_Code/Robo_Arm_Code.ino`: Arduino servo control sketch.
- `web/index.html`: Browser-based Web Serial control dashboard.
- `web/server.js`: Optional Express static server and Socket.IO-to-Serial bridge.
- `web/package.json`: Node.js dependencies (`express`, `serialport`, `socket.io`) and start script.
- `.env.example`: Environment variable defaults for `web/server.js`.
- `LICENSE`: MIT license.

## Setup and Run

1. Open `firmware/Robo_Arm_Code/Robo_Arm_Code.ino` in the Arduino IDE, select your board and port, and upload.
2. Open `web/index.html` in Chrome or Edge.
3. Click "Connect to Arduino", select the Arduino serial port, and hold any joint button to move.

Optional static hosting via Node.js:
```bash
cd web
npm install
npm start
```
Then open `http://localhost:3000`. By default `ENABLE_SERIAL_BRIDGE=false` so the server does not lock `COM3` while using Web Serial.

## Missing Items

- Exact Arduino board model, RC servo models, and external power supply specs.
- Wiring diagram, CAD/STL files, and build photos or demo GIFs.
