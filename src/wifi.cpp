#include <WiFi.h>

#ifndef STASSID
#define STASSID "your-ssid"
#define STAPSK "your-password"
#endif

#include "esp_log.h"
static const char* TAG = (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__);

namespace wifi {
  const char* ssid = STASSID;
  const char* password = STAPSK;
  
  void setup() {
    // put your setup code here, to run once:
    ESP_LOGI(TAG, "Connecting to %s", ssid);
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    while (WiFi.waitForConnectResult() != WL_CONNECTED) {
      ESP_LOGE(TAG, "Connection Failed! Rebooting...");
      delay(5000);
      ESP.restart();
    }
    ESP_LOGI(TAG, "IP Address: %s", WiFi.localIP().toString().c_str());
  }

  void loop() {
    // put your main code here, to run repeatedly:
  }
}
