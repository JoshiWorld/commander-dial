
#include "graphics.hpp"

#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"

namespace {

constexpr char TAG[] = "Graphics";

} // namespace

namespace commander {

esp_err_t Graphics::initialize(Display &display) {
  if (initialized_) {
    return ESP_OK;
  }

  ESP_LOGI(TAG, "Initializing LVGL");

  lv_init();

  lv_tick_set_cb(getTick);

  drawBuffer_ = heap_caps_malloc(Display::BUFFER_SIZE,
                                 MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);

  if (drawBuffer_ == nullptr) {
    ESP_LOGE(TAG, "Draw buffer allocation failed");

    return ESP_ERR_NO_MEM;
  }

  lvDisplay_ = lv_display_create(Display::WIDTH, Display::HEIGHT);

  if (lvDisplay_ == nullptr) {
    heap_caps_free(drawBuffer_);
    drawBuffer_ = nullptr;

    return ESP_ERR_NO_MEM;
  }

  lv_display_set_color_format(lvDisplay_, LV_COLOR_FORMAT_RGB565);

  lv_display_set_user_data(lvDisplay_, &display);

  lv_display_set_buffers(lvDisplay_, drawBuffer_, nullptr, Display::BUFFER_SIZE,
                         LV_DISPLAY_RENDER_MODE_PARTIAL);

  lv_display_set_flush_cb(lvDisplay_, flushCallback);

  lv_display_set_default(lvDisplay_);

  initialized_ = true;

  ESP_LOGI(TAG, "LVGL initialized. Draw buffer: %lu bytes",
           static_cast<unsigned long>(Display::BUFFER_SIZE));

  return ESP_OK;
}

uint32_t Graphics::getTick() {
  return static_cast<uint32_t>(esp_timer_get_time() / 1000);
}

uint32_t Graphics::update() {
  if (!initialized_) {
    return 10;
  }

  return lv_timer_handler();
}

void Graphics::flushCallback(lv_display_t *display, const lv_area_t *area,
                             uint8_t *pixels) {
  auto *hardwareDisplay =
      static_cast<Display *>(lv_display_get_user_data(display));

  const int width = area->x2 - area->x1 + 1;

  const int height = area->y2 - area->y1 + 1;

  const uint32_t pixelCount = static_cast<uint32_t>(width * height);

  // Convert RGB565 to the byte order
  // expected by our SPI display.
  lv_draw_sw_rgb565_swap(pixels, pixelCount);

  const esp_err_t result =
      hardwareDisplay->drawBitmap(area->x1, area->y1, width, height, pixels);

  ESP_ERROR_CHECK(result);

  // DMA has completed. LVGL may now
  // reuse its draw buffer.
  lv_display_flush_ready(display);
}

} // namespace commander
