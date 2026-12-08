#include <cinttypes>
#include <cstdint>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_app_desc.h"
#include "esp_chip_info.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_timer.h"

#include "driver/gpio.h"
#include "esp_err.h"

namespace {

constexpr char TAG[] = "CommanderDial";

constexpr int32_t STARTING_LIFE = 40;
constexpr uint32_t HEARTBEAT_INTERVAL_MS = 1000;
constexpr gpio_num_t STATUS_LED_PIN = GPIO_NUM_7;

void printDeviceInformation() {
  esp_chip_info_t chipInfo{};
  esp_chip_info(&chipInfo);

  const esp_app_desc_t *appInfo = esp_app_get_description();

  ESP_LOGI(TAG, "==============================");
  ESP_LOGI(TAG, "Commander Dial");
  ESP_LOGI(TAG, "Firmware: %s", appInfo->version);
  ESP_LOGI(TAG, "ESP-IDF: %s", esp_get_idf_version());
  ESP_LOGI(TAG, "CPU cores: %d", chipInfo.cores);
  ESP_LOGI(TAG, "Starting life: %" PRId32, STARTING_LIFE);

  ESP_LOGI(TAG, "Free heap: %" PRIu32 " bytes", esp_get_free_heap_size());

  ESP_LOGI(TAG, "==============================");
}

void runHeartbeat() {
  bool ledState = false;

  while (true) {
    ledState = !ledState;

    ESP_ERROR_CHECK(gpio_set_level(STATUS_LED_PIN, ledState ? 1 : 0));

    ESP_LOGI(TAG, "Status LED: %s", ledState ? "ON" : "OFF");

    vTaskDelay(pdMS_TO_TICKS(HEARTBEAT_INTERVAL_MS));
  }
}

void initializeStatusLed() {
  ESP_ERROR_CHECK(gpio_reset_pin(STATUS_LED_PIN));

  ESP_ERROR_CHECK(gpio_set_direction(STATUS_LED_PIN, GPIO_MODE_OUTPUT));

  ESP_ERROR_CHECK(gpio_set_level(STATUS_LED_PIN, 0));
}

} // namespace

extern "C" void app_main(void) {
  printDeviceInformation();
  initializeStatusLed();
  runHeartbeat();
}
