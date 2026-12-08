
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_err.h"
#include "esp_log.h"


#include "display.hpp"

namespace {

constexpr char TAG[] = "CommanderDial";

commander::Display display;

struct TestColor {
  const char *name;
  uint16_t value;
};

constexpr TestColor TEST_COLORS[] = {{"RED", 0xF800},
                                     {"GREEN", 0x07E0},
                                     {"BLUE", 0x001F},
                                     {"WHITE", 0xFFFF},
                                     {"BLACK", 0x0000}};

void runColorTest() {
  for (const auto &color : TEST_COLORS) {
    ESP_LOGI(TAG, "Testing color: %s", color.name);

    ESP_ERROR_CHECK(display.fill(color.value));

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void drawColorBars() {
  constexpr int BAR_WIDTH = commander::Display::WIDTH / 5;

  int x = 0;

  for (const auto &color : TEST_COLORS) {
    ESP_ERROR_CHECK(display.fillRect(x, 0, BAR_WIDTH,
                                     commander::Display::HEIGHT, color.value));

    x += BAR_WIDTH;
  }

  ESP_LOGI(TAG, "Color bars rendered");
}

} // namespace

extern "C" void app_main(void) {
  ESP_LOGI(TAG, "Commander Dial - Display Test");

  ESP_ERROR_CHECK(display.initialize());

  runColorTest();
  drawColorBars();

  ESP_LOGI(TAG, "Display test completed");
}
