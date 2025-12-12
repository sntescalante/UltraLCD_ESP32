#include <Arduino.h>
#include <Wire.h>
#include "UltrasonicSensor.h"
#include "LCDdisplay.h"

#define TRIG_PIN 5
#define ECHO_PIN 18
#define RED_LED 12

UltrasonicSensor ultraSensor(TRIG_PIN, ECHO_PIN);
LCD lcd;

void setup() {
  Serial.begin(9600);

  Wire.begin(21, 22);

  ultraSensor.begin();
  lcd.begin();

  pinMode(RED_LED, OUTPUT);
}

void loop() {
  float distance = ultraSensor.getDistance();
  Serial.println(distance);
  lcd.printLine(0, "Dist: " + String(distance));
  if (distance < 5) {
    digitalWrite(RED_LED, HIGH);
  } else {
    digitalWrite(RED_LED, LOW);
  }
  delay(1000);
}
