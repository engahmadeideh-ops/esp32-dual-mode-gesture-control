# Hardware Wiring & Bill of Materials (BOM)

## Bill of Materials
| Component | Quantity | Role |
|---|---|---|
| ESP32 DevKit V1 | 1 | Main Microcontroller + BLE |
| MPU6050 Module | 1 | Gyroscope / Accelerometer Fail-Safe |
| SG90 / MG996R Servo (180°) | 1 | Directional Actuator |
| 5mm High-Brightness LED + 220Ω Resistor | 1 | Servo-Mounted PWM Light |
| 1.8" ST7735 TFT Display (SPI) | 1 | Real-Time Status HUD |
| 5V External Power Supply (for Servo) | 1 | Stable Current Delivery |

## Pinout Table
| Module | Module Pin | ESP32 GPIO | Notes |
|---|---|---|---|
| **Servo Motor** | Signal (Orange/Yellow) | `GPIO 13` | Power via external 5V; share GND |
| **LED** | Anode (+) | `GPIO 12` | Through 220Ω resistor |
| **MPU6050** | SDA / SCL | `GPIO 21` / `GPIO 22` | 3.3V power |
| **TFT Display** | CS / RST / DC | `GPIO 5` / `GPIO 4` / `GPIO 2` | SPI (MOSI=23, SCK=18) |
