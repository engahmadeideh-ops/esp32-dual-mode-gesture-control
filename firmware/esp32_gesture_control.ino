#include <Arduino.h>
#include <Wire.h>
#include <ESP32Servo.h>
#include <MPU6050.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// ===================== Pin Definitions =====================
#define SERVO_PIN      13
#define LED_PIN        12
#define TFT_CS         5
#define TFT_RST        4
#define TFT_DC         2
// I2C for MPU6050: SDA = 21, SCL = 22 (Default ESP32)

// ===================== BLE Configuration =====================
#define SERVICE_UUID        "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"

// ===================== Objects & State =====================
Servo myServo;
MPU6050 mpu;
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

bool deviceConnected = false;
float targetAngle = 90.0;
float currentAngle = 90.0;
float targetBrightness = 0.0;
float currentBrightness = 0.0;

// EMA smoothing factor (0.0 - 1.0): lower = smoother, higher = faster response
const float EMA_ALPHA = 0.25;
unsigned long lastHudUpdate = 0;

// ===================== BLE Callbacks =====================
class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    deviceConnected = true;
  }
  void onDisconnect(BLEServer* pServer) {
    deviceConnected = false;
    pServer->getAdvertising()->start(); // Restart advertising for reconnection
  }
};

class RxCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* pCharacteristic) {
    String rxValue = pCharacteristic->getValue().c_str();
    rxValue.trim();

    // Expected packet format: <angle,brightness> e.g. <90,200>
    if (rxValue.startsWith("<") && rxValue.endsWith(">")) {
      int commaIdx = rxValue.indexOf(',');
      if (commaIdx > 1) {
        int angle = rxValue.substring(1, commaIdx).toInt();
        int brightness = rxValue.substring(commaIdx + 1, rxValue.length() - 1).toInt();
        targetAngle = constrain(angle, 0, 180);
        targetBrightness = constrain(brightness, 0, 255);
      }
    }
  }
};

// ===================== HUD Helper =====================
void updateHUD(const char* modeText, uint16_t modeColor) {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextWrap(false);

  tft.setCursor(8, 10);
  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(1);
  tft.println("ESP32 TOUCHLESS HUD");

  tft.drawFastHLine(0, 24, 128, ST77XX_WHITE);

  tft.setCursor(8, 36);
  tft.setTextColor(modeColor);
  tft.setTextSize(1);
  tft.print("MODE: ");
  tft.println(modeText);

  tft.setCursor(8, 60);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.print("ANG: ");
  tft.print((int)currentAngle);
  tft.println("d");

  tft.setCursor(8, 90);
  tft.setTextColor(ST77XX_YELLOW);
  tft.print("LED: ");
  tft.print(map((int)currentBrightness, 0, 255, 0, 100));
  tft.println("%");
}

// ===================== Setup =====================
void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  // Servo & LED PWM setup
  myServo.attach(SERVO_PIN, 500, 2400);
  myServo.write(90);
  pinMode(LED_PIN, OUTPUT);

  // MPU6050 Init
  mpu.initialize();

  // TFT Init
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  updateHUD("INIT...", ST77XX_WHITE);

  // BLE Init
  BLEDevice::init("ESP32_Gesture_Control");
  BLEServer* pServer = BLEDevice::createServer();
  pServer->setCallbacks(new ServerCallbacks());

  BLEService* pService = pServer->createService(SERVICE_UUID);
  BLECharacteristic* pCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR
  );
  pCharacteristic->setCallbacks(new RxCallbacks());
  pService->start();

  pServer->getAdvertising()->start();
}

// ===================== Main Loop =====================
void loop() {
  if (!deviceConnected) {
    // Mode 2: MPU6050 Gyroscope Fail-Safe
    int16_t ax, ay, az;
    mpu.getAcceleration(&ax, &ay, &az);
    float tiltAngle = atan2(ax, az) * 180.0 / PI;
    targetAngle = constrain(map((int)tiltAngle, -90, 90, 0, 180), 0, 180);
    targetBrightness = map((int)targetAngle, 0, 180, 30, 255);
  }

  // Apply EMA smoothing filter to eliminate servo jitter
  currentAngle = (EMA_ALPHA * targetAngle) + ((1.0 - EMA_ALPHA) * currentAngle);
  currentBrightness = (EMA_ALPHA * targetBrightness) + ((1.0 - EMA_ALPHA) * currentBrightness);

  // Drive actuators
  myServo.write((int)currentAngle);
  analogWrite(LED_PIN, (int)currentBrightness);

  // Refresh HUD every 250ms
  if (millis() - lastHudUpdate > 250) {
    lastHudUpdate = millis();
    if (deviceConnected) {
      updateHUD("AI VISION (BLE)", ST77XX_GREEN);
    } else {
      updateHUD("GYRO FAIL-SAFE", ST77XX_ORANGE);
    }
  }

  delay(15);
}
