#include <Arduino.h>

#include "esp_log.h"
static const char* TAG = (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__);

#ifndef MONITOR_SPEED
#define MONITOR_SPEED 9600
#endif

void setup() {
  // put your setup code here, to run once:
  Serial.begin(MONITOR_SPEED);
  Serial.setDebugOutput(true);
}

void loop() {
  // put your main code here, to run repeatedly:
}
