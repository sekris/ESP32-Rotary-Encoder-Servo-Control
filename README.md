# ESP32 Rotary Encoder Servo Control

A small electronics experiment using an **ESP32**, a **KY-040 rotary encoder**, and an **SG90 micro servo**.

The rotary encoder provides manual control over the servo's angular position. The ESP32 reads the encoder's quadrature signals and generates a 50 Hz PWM signal to control the servo.

![Example_Img](example/example_img.jpg)

![Example_GIF](example/example_gif.gif)

## Hardware

- ESP32 development board
- KY-040 rotary encoder module
- SG90 micro servo
- External 5V power supply for the servo
- Jumper wires

## Features

- Clockwise and counterclockwise encoder rotation
- Servo position adjustment in 5° increments
- Position constrained between 0° and 180°
- Encoder push button resets the servo to 90°
- Current target angle displayed in the Serial Monitor

## Pin Configuration

| Component | Pin | ESP32 GPIO |
|---|---|---|
| Encoder | CLK | GPIO 32 |
| Encoder | DT | GPIO 33 |
| Encoder | SW | GPIO 25 |
| Encoder | VCC | 3.3V |
| Encoder | GND | GND |
| Servo | PWM | GPIO 18 |
| Servo | VCC | External 5V |
| Servo | GND | Common GND |

**Important:** The servo uses an external 5V supply. The ESP32 and servo power supply must share a common ground.

## Software

- Arduino IDE
- ESP32 Arduino Core
- [ESP32Servo](https://github.com/madhephaestus/ESP32Servo) library

## How It Works

1. The ESP32 reads the encoder's CLK and DT signals to determine rotation direction.
2. Each encoder detent changes the target servo position by 5°.
3. The ESP32 generates a 50 Hz PWM signal to command the servo.
4. Pressing the encoder button resets the target position to 90°.

The current target angle is printed to the Serial Monitor at 115200 baud.

## Purpose

This project was built as a quick hardware experiment to explore rotary encoder input, quadrature decoding, GPIO handling, and PWM-based servo control using the ESP32.
