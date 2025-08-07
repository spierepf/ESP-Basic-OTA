#include <Arduino.h>

#include "wifi.hpp"
#include "ota.hpp"

#include "esp_log.h"
static const char* TAG = (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__);

#ifndef MONITOR_SPEED
#define MONITOR_SPEED 9600
#endif

void setup() {
  // put your setup code here, to run once:
  Serial.begin(MONITOR_SPEED);
  Serial.setDebugOutput(true);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);

  wifi::setup();
  ota::setup();

  digitalWrite(LED_BUILTIN, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
  wifi::loop();
  ota::loop();
}
