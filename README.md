# Dual-Mode AI Hand Gesture & Gyroscope Control System (ESP32)

A touchless, dual-mode embedded control system built on the **ESP32**. It combines real-time **AI Hand Gesture Recognition** via a smartphone camera over Bluetooth Low Energy (**BLE**) with an onboard **MPU6050 Gyroscope** fail-safe mode for uninterrupted reliability.

## Key Features
- **Mode 1 — Mobile AI Vision (Primary):** Uses **MediaPipe Hand Landmarker** on a smartphone to track hand gestures in real time and transmit control commands directly to the ESP32 via BLE.
- **Mode 2 — Gyroscope Fail-Safe (Backup):** Seamlessly switches to an onboard **MPU6050** sensor when camera vision is unavailable, ensuring continuous hardware control.
- **Precision Actuation:**
  - **180° Servo Motor:** Controls directional positioning smoothly.
  - **PWM LED Dimming:** Mounted directly on the servo arm; brightness scales dynamically based on the pinch distance between the thumb and index finger.
- **Onboard HUD:** Real-time system telemetry, active mode, and actuator states displayed on a **TFT screen**.

## Tech Stack & Hardware
- **Microcontroller:** ESP32
- **Communication:** Bluetooth Low Energy (BLE)
- **AI / Computer Vision:** MediaPipe Hand Landmarker (Smartphone)
- **Sensors & Actuators:** MPU6050 Gyroscope, 180° Servo Motor, LED (PWM), TFT Display
- **Languages:** C++ (ESP32 Firmware), HTML/JS (Mobile Vision)

## Repository Structure
- `/firmware` — ESP32 source code (BLE receiver, PWM control, MPU6050 & TFT logic)
- `/mobile-vision` — Smartphone hand-tracking and BLE transmission web app
- `/hardware` — Wiring diagram table and Bill of Materials (BOM)
- `/media` — Demo images, GIFs, and wiring references

## Demo
<!-- استبدل الرابط أدناه باسم الصورة أو الـ GIF الذي سترفعه في مجلد media -->
![Project Demo](media/demo.gif)
