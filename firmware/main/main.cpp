
#include <algorithm>
#include <cinttypes>
#include <cstdint>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_err.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"


#include "display.hpp"
#include "graphics.hpp"
#include "ui.hpp"

namespace {

constexpr char TAG[] = "CommanderDial";

constexpr int32_t STARTING_LIFE = 40;

constexpr int64_t DEMO_INTERVAL_US = 2 * 1000 * 1000;

commander::Display display;
commander::Graphics graphics;
commander::UI ui;

} // namespace

extern "C" void app_main(void) {
  ESP_LOGI(TAG, "Commander Dial - Graphics Test");

  ESP_ERROR_CHECK(display.initialize());

  ESP_ERROR_CHECK(graphics.initialize(display));

  ui.initialize();

  ESP_LOGI(TAG, "Free internal RAM: %u bytes",
           static_cast<unsigned>(
               heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)));

  ESP_LOGI(TAG, "Free DMA RAM: %u bytes",
           static_cast<unsigned>(heap_caps_get_free_size(MALLOC_CAP_DMA)));

  int32_t life = STARTING_LIFE;

  ui.setLife(life);

  int64_t lastUpdate = esp_timer_get_time();

  ESP_LOGI(TAG, "Application initialized");

  while (true) {
    const int64_t now = esp_timer_get_time();

    if (now - lastUpdate >= DEMO_INTERVAL_US) {
      lastUpdate = now;

      life = life <= -5 ? STARTING_LIFE : life - 1;

      ui.setLife(life);

      ESP_LOGI(TAG, "Life total: %" PRId32, life);
    }

    const uint32_t nextUpdate = graphics.update();

    const uint32_t delayMs = std::clamp<uint32_t>(nextUpdate, 5, 20);

    const TickType_t delayTicks = pdMS_TO_TICKS(delayMs);

    vTaskDelay(delayTicks > 0 ? delayTicks : 1);
  }
}
