#include <ArduinoOTA.h>

#include "esp_log.h"
static const char* TAG = (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__);

namespace ota {
  void setup() {
    // put your setup code here, to run once:
    // Port defaults to 3232
    // ArduinoOTA.setPort(3232);

    // Hostname defaults to esp3232-[MAC]
#ifdef HOSTNAME
    ArduinoOTA.setHostname(HOSTNAME);
#endif

    // No authentication by default
#ifdef OTA_PASSWORD
    ArduinoOTA.setPassword(OTA_PASSWORD);
#endif

    // Password can be set with it's md5 value as well
    // MD5(admin) = 21232f297a57a5a743894a0e4a801fc3
    // ArduinoOTA.setPasswordHash("21232f297a57a5a743894a0e4a801fc3");

    ArduinoOTA
      .onStart([]() {
        digitalWrite(LED_BUILTIN, HIGH);
        String type;
        if (ArduinoOTA.getCommand() == U_FLASH) {
          type = "sketch";
        } else {  // U_SPIFFS
          type = "filesystem";
        }

        // NOTE: if updating SPIFFS this would be the place to unmount SPIFFS using SPIFFS.end()
        ESP_LOGI(TAG, "Updating %s", type);
      })
      .onEnd([]() {
        ESP_LOGI(TAG, "Update complete");
        digitalWrite(LED_BUILTIN, LOW);
      })
      .onProgress([](unsigned int progress, unsigned int total) {
        digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
        ESP_LOGV(TAG, "Update progress: %u%%", (progress / (total / 100)));
      })
      .onError([](ota_error_t error) {
        switch(error) {
          case OTA_AUTH_ERROR:
            ESP_LOGE(TAG, "Auth Failed");
            break;
          case OTA_BEGIN_ERROR:
            ESP_LOGE(TAG, "Begin Failed");
            break;
          case OTA_CONNECT_ERROR:
            ESP_LOGE(TAG, "Connect Failed");
            break;
          case OTA_RECEIVE_ERROR:
            ESP_LOGE(TAG, "Receive Failed");
            break;
          case OTA_END_ERROR:
            ESP_LOGE(TAG, "End Failed");
            break;
        }
        digitalWrite(LED_BUILTIN, LOW);
      });

    ArduinoOTA.begin();
  }

  void loop() {
    // put your main code here, to run repeatedly:
    ArduinoOTA.handle();
  }
}
