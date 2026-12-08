
#pragma once

#include <cstdint>

#include "esp_err.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"

namespace commander {

class Display final {
public:
  static constexpr int WIDTH = 240;
  static constexpr int HEIGHT = 240;

  Display() = default;

  Display(const Display &) = delete;
  Display &operator=(const Display &) = delete;

  esp_err_t initialize();

  esp_err_t fill(uint16_t color);

  esp_err_t fillRect(int x, int y, int width, int height, uint16_t color);

  static constexpr uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue) {
    return static_cast<uint16_t>(((red & 0xF8) << 8) | ((green & 0xFC) << 3) |
                                 (blue >> 3));
  }

  static constexpr int BUFFER_ROWS = 20;

  static constexpr uint32_t BUFFER_SIZE =
      WIDTH * BUFFER_ROWS * sizeof(uint16_t);

  esp_err_t drawBitmap(int x, int y, int width, int height, const void *pixels);

private:
  esp_lcd_panel_io_handle_t io_ = nullptr;
  esp_lcd_panel_handle_t panel_ = nullptr;

  bool initialized_ = false;
};

} // namespace commander
