#include <Wire.h>
#include <SparkFun_APDS9960.h>

SparkFun_APDS9960 apds = SparkFun_APDS9960();

// ---------- Pins ----------
#define FAN_RELAY 26
#define LED_PIN   27
#define SDA_PIN   21
#define SCL_PIN   22

// Most relay modules are active-LOW (pin LOW = relay energized).
// If the fan does the OPPOSITE of what the Serial Monitor says,
// change this to true.
#define RELAY_ACTIVE_HIGH false

#define GESTURE_COOLDOWN 600

bool fanState = false;
bool ledState = false;
unsigned long lastGestureTime = 0;

// Fan is on NC: fan ON = relay idle, fan OFF = relay energized
void setFan(bool on) {
  bool energize = !on;
  bool level = RELAY_ACTIVE_HIGH ? energize : !energize;
  digitalWrite(FAN_RELAY, level ? HIGH : LOW);
  fanState = on;
}

void setLed(bool on) {
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  ledState = on;
}

void setup() {
  Serial.begin(115200);

  // Set the level first, then enable the pin, to keep the glitch short
  bool offLevel = RELAY_ACTIVE_HIGH ? HIGH : LOW;   // energized = fan OFF
  digitalWrite(FAN_RELAY, offLevel);
  pinMode(FAN_RELAY, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  setFan(false);
  setLed(false);

  delay(500);
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!apds.init()) {
    Serial.println("APDS-9960 init FAILED - check wiring");
    while (1);
  }
  Serial.println("APDS-9960 initialized");

  apds.setGestureGain(GGAIN_1X);

  if (apds.enableGestureSensor(false)) {
    Serial.println("Ready - swipe 5-8 cm above the sensor");
  } else {
    Serial.println("Gesture sensor failed to start");
  }
}

void loop() {
  if (!apds.isGestureAvailable()) return;

  int gesture = apds.readGesture();

  if (millis() - lastGestureTime < GESTURE_COOLDOWN) return;

  switch (gesture) {
    case DIR_RIGHT:
      setFan(!fanState);
      Serial.println(fanState ? "RIGHT -> Fan ON" : "RIGHT -> Fan OFF");
      lastGestureTime = millis();
      break;

    case DIR_LEFT:
      setLed(!ledState);
      Serial.println(ledState ? "LEFT -> LED ON" : "LEFT -> LED OFF");
      lastGestureTime = millis();
      break;

    case DIR_UP:
      setFan(true);
      setLed(true);
      Serial.println("UP -> All ON");
      lastGestureTime = millis();
      break;

    case DIR_DOWN:
      setFan(false);
      setLed(false);
      Serial.println("DOWN -> All OFF");
      lastGestureTime = millis();
      break;

    default:
      break;
  }
}