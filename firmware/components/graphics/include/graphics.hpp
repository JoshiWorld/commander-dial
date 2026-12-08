
#pragma once

#include <cstdint>

#include "esp_err.h"
#include "lvgl.h"

#include "display.hpp"

namespace commander {

class Graphics final {
public:
  Graphics() = default;

  Graphics(const Graphics &) = delete;
  Graphics &operator=(const Graphics &) = delete;

  esp_err_t initialize(Display &display);

  uint32_t update();

private:
  static uint32_t getTick();

  static void flushCallback(lv_display_t *display, const lv_area_t *area,
                            uint8_t *pixels);

  lv_display_t *lvDisplay_ = nullptr;

  void *drawBuffer_ = nullptr;

  bool initialized_ = false;
};

} // namespace commander
