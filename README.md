# 🤖 10-DOF Dancing Robot

A simple yet effective control system for a 10-DOF (Degree of Freedom) Bipedal/Humanoid Robot using **Arduino** and the **PCA9685** 16-channel PWM driver.

## 🎥 Demo Video

Click the image below to watch the robot dance:

[Click here to watch the Demo Video](https://youtu.be/eFbIRL3UvZc)

*(Or put your video link here if not using YouTube)*

## 🛠 Hardware Requirements

To build this robot, you will need:

* **Microcontroller:** Arduino Uno, Nano, or Mega 2560.
* **Driver:** PCA9685 16-Channel 12-bit PWM/Servo Driver (I2C interface).
* **Actuators:** 10x Servo Motors (SG90, MG90S, or MG996R).
* **Power Supply:** External 5V Power Supply (min 3A recommended). **Do not power servos directly from Arduino.**

## 🔌 Wiring & Pin Mapping

### PCA9685 Connection
| PCA9685 Pin | Arduino Pin (Uno/Nano) | Arduino Pin (Mega) |
| :--- | :--- | :--- |
| VCC | 5V | 5V |
| GND | GND | GND |
| SDA | A4 | 20 |
| SCL | A5 | 21 |

### Servo Mapping (Based on Code)
The servos are connected to the PCA9685 channels as follows:

| Channel | Function / Group |
| :--- | :--- |
| **0 - 3** | Group 1 (Simultaneous Movement) |
| **4** | Left Leg/Arm (Combined with Ch 5) |
| **5** | Right Leg/Arm (Combined with Ch 4) |
| **6 - 9** | Group 2 (Simultaneous Movement) |

## 💻 Software Setup

1.  Install **Arduino IDE**.
2.  Install the library: **Adafruit PWM Servo Driver Library**.
    * Sketch -> Include Library -> Manage Libraries -> Search for "Adafruit PWM Servo Driver".
3.  Upload `dancing_robot.ino` to your board.

## ⚠️ Notes
* Ensure the external power supply grounds are connected to the Arduino GND.
* If the robot jitters or resets, check your power supply current (Amps).

---
*Created by Le Trong Nghia*