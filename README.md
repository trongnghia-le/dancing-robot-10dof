# 🤖 10-DOF Bipedal Dancing Robot (Pro Edition)

![Arduino](https://img.shields.io/badge/Arduino-Uno-blue.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)
![Status](https://img.shields.io/badge/Status-Active-brightgreen.svg)

A high-performance **10-DOF Humanoid Robot** capable of dancing to music beats autonomously. Unlike traditional hard-coded robots, this project utilizes **Sine Wave Algorithms (Oscillators)** to generate smooth, organic, and complex movements like the Moonwalk, Twerking, and Wave motions.

It features **Beat Detection** via a sound sensor and **Auto-Calibration** to adapt to environmental noise.

## 🎥 Demo

[![Watch the video](https://img.youtube.com/vi/watch?v=eFbIRL3UvZc/maxresdefault.jpg)](https://youtu.be/watch?v=eFbIRL3UvZc)

> *Click the image above to watch the robot in action!*

## ✨ Key Features

* **Organic Movement:** Uses `sin(t)` and `cos(t)` math functions for fluid, non-robotic motion.
* **Reactive Audio System:** Detects bass/beats using the KY-038/037 sensor to trigger dance moves.
* **Auto-Calibration:** Automatically measures ambient noise floor on startup to adjust sensitivity.
* **Randomized Choreography:** Randomly selects dance moves (Moonwalk, Twerk, Zombie, Crazy Wave) to keep the performance fresh.
* **Inverse Kinematics (Simplified):** Ankles automatically adjust to keep feet parallel to the ground during leg movements.

## 🛠 Hardware Requirements

| Component | Quantity | Description |
| :--- | :--- | :--- |
| **Arduino Uno R3** | 1 | The brain of the robot. |
| **PCA9685 Driver** | 1 | 16-Channel 12-bit PWM/Servo Driver (I2C). |
| **MG996R Servo** | 10 | High-torque metal gear servos (50Hz). |
| **Sound Sensor** | 1 | KY-037 or KY-038 (Microphone module). |
| **Power Supply** | 1 | **5V - 10A (External)**. Do NOT power via USB. |
| **3D Printed Frame** | 1 | 10-DOF Bipedal frame (Legs: 3 DOF, Arms: 2 DOF). |

## 🔌 Wiring & Pin Mapping

**⚠️ CRITICAL WARNING:**
* Always connect the **GND** of the External Power Supply, PCA9685, and Arduino together (Common Ground).
* **NEVER** connect the Servo Power (V+) to the Arduino's 5V pin. It will fry your board.

### 1. PCA9685 Connection (I2C)
| PCA9685 Pin | Arduino Pin |
| :--- | :--- |
| **VCC** | 5V |
| **GND** | GND |
| **SDA** | A4 |
| **SCL** | A5 |
| **V+ (Terminal)** | **External 5V (+) source** |
| **GND (Terminal)** | **External GND (-) source** |

### 2. Servo Mapping (Crucial for Code Logic)

| Body Part | Joint Name | PCA9685 Channel |
| :--- | :--- | :--- |
| **Left Arm** | Shoulder | `0` |
| **Left Arm** | Elbow | `1` |
| **Right Arm** | Shoulder | `2` |
| **Right Arm** | Elbow | `3` |
| **Left Leg** | Thigh (Hip) | `4` |
| **Right Leg** | Thigh (Hip) | `5` |
| **Left Leg** | Knee | `6` |
| **Right Leg** | Knee | `7` |
| **Left Leg** | Ankle | `8` |
| **Right Leg** | Ankle | `9` |

### 3. Sound Sensor
* **A0** -> Arduino **A0**
* **G** -> GND
* **+** -> 5V

## 💻 Software Installation

1.  **Install Arduino IDE**.
2.  Install the required library:
    * Go to `Sketch` -> `Include Library` -> `Manage Libraries...`
    * Search for **Adafruit PWM Servo Driver** and install it.
3.  Open `dancing_robot.ino`.
4.  Connect Arduino via USB.
5.  **Upload** the code.

## ⚙️ Calibration & Tuning

### 1. Mechanical Zeroing
When the code starts, the robot moves to `goHome()` (90 degrees).
* **Action:** Assemble the servo horns while the robot is powered and in this state.
* **Goal:** Legs must be perfectly straight. Arms should be horizontal or at resting position.

### 2. Sound Sensitivity
* **Hardware:** Turn the blue potentiometer on the KY-038 sensor until the Signal LED **just turns off**. It should flicker when you clap.
* **Software:**
    * Open Serial Monitor (9600 baud).
    * Check the `Threshold` value printed.
    * If the robot is too sensitive (dances without music), increase the offset in `setup()`: `soundThreshold = noiseFloor + 100;`
    * If the robot is deaf, decrease the offset.

## 🤝 Contributing

Pull requests are welcome. For major changes, please open an issue first to discuss what you would like to change.

---
*Project created by Le Trong Nghia*