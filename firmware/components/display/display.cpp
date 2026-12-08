
#include "display.hpp"

#include <algorithm>
#include <cstddef>

#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_heap_caps.h"
#include "esp_lcd_gc9a01.h"
#include "esp_log.h"

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

namespace {

constexpr char TAG[] = "Display";

constexpr spi_host_device_t LCD_HOST = SPI2_HOST;

constexpr gpio_num_t PIN_MOSI = GPIO_NUM_11;
constexpr gpio_num_t PIN_SCLK = GPIO_NUM_12;
constexpr gpio_num_t PIN_CS = GPIO_NUM_10;
constexpr gpio_num_t PIN_DC = GPIO_NUM_9;
constexpr gpio_num_t PIN_RST = GPIO_NUM_14;

constexpr int SPI_CLOCK_HZ = 20 * 1000 * 1000;

SemaphoreHandle_t transferDone = nullptr;

bool onColorTransferDone(esp_lcd_panel_io_handle_t io,
                         esp_lcd_panel_io_event_data_t *eventData,
                         void *userContext) {
  auto semaphore = static_cast<SemaphoreHandle_t>(userContext);

  BaseType_t taskWoken = pdFALSE;

  xSemaphoreGiveFromISR(semaphore, &taskWoken);

  return taskWoken == pdTRUE;
}

} // namespace

namespace commander {

esp_err_t Display::initialize() {
  if (initialized_) {
    return ESP_OK;
  }

  ESP_LOGI(TAG, "Initializing SPI bus");

  spi_bus_config_t busConfig{};

  busConfig.mosi_io_num = PIN_MOSI;
  busConfig.miso_io_num = -1;
  busConfig.sclk_io_num = PIN_SCLK;
  busConfig.quadwp_io_num = -1;
  busConfig.quadhd_io_num = -1;

  busConfig.max_transfer_sz = WIDTH * BUFFER_ROWS * sizeof(uint16_t);

  ESP_ERROR_CHECK(spi_bus_initialize(LCD_HOST, &busConfig, SPI_DMA_CH_AUTO));

  transferDone = xSemaphoreCreateBinary();

  if (transferDone == nullptr) {
    return ESP_ERR_NO_MEM;
  }

  ESP_LOGI(TAG, "Initializing panel IO");

  esp_lcd_panel_io_spi_config_t ioConfig{};

  ioConfig.cs_gpio_num = PIN_CS;
  ioConfig.dc_gpio_num = PIN_DC;
  ioConfig.spi_mode = 0;
  ioConfig.pclk_hz = SPI_CLOCK_HZ;

  ioConfig.trans_queue_depth = 1;

  ioConfig.lcd_cmd_bits = 8;
  ioConfig.lcd_param_bits = 8;

  ioConfig.on_color_trans_done = onColorTransferDone;

  ioConfig.user_ctx = transferDone;

  ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_HOST,
                                           &ioConfig, &io_));

  ESP_LOGI(TAG, "Initializing GC9A01");

  esp_lcd_panel_dev_config_t panelConfig{};

  panelConfig.reset_gpio_num = PIN_RST;
  panelConfig.rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB;

  panelConfig.bits_per_pixel = 16;

  ESP_ERROR_CHECK(esp_lcd_new_panel_gc9a01(io_, &panelConfig, &panel_));

  ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_));

  ESP_ERROR_CHECK(esp_lcd_panel_init(panel_));

  // The GC9A01 powers up with inverted colors. INVON restores normal RGB565.
  ESP_ERROR_CHECK(esp_lcd_panel_invert_color(panel_, true));

  ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel_, true));

  initialized_ = true;

  ESP_LOGI(TAG, "Display initialized: %dx%d", WIDTH, HEIGHT);

  return ESP_OK;
}

esp_err_t Display::fill(uint16_t color) {
  return fillRect(0, 0, WIDTH, HEIGHT, color);
}

esp_err_t Display::fillRect(int x, int y, int width, int height,
                            uint16_t color) {
  if (!initialized_) {
    return ESP_ERR_INVALID_STATE;
  }

  if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT || width <= 0 ||
      height <= 0 || width > WIDTH - x || height > HEIGHT - y) {
    return ESP_ERR_INVALID_ARG;
  }

  const size_t pixelCount = width * BUFFER_ROWS;

  auto *buffer = static_cast<uint16_t *>(heap_caps_malloc(
      pixelCount * sizeof(uint16_t), MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));

  if (buffer == nullptr) {
    return ESP_ERR_NO_MEM;
  }

  // RGB565: most significant byte first.
  const uint16_t wireColor = static_cast<uint16_t>((color << 8) | (color >> 8));

  std::fill_n(buffer, pixelCount, wireColor);

  esp_err_t result = ESP_OK;

  for (int offset = 0; offset < height; offset += BUFFER_ROWS) {
    const int rows = std::min(BUFFER_ROWS, height - offset);

    result = drawBitmap(x, y + offset, width, rows, buffer);

    if (result != ESP_OK) {
      break;
    }
  }

  heap_caps_free(buffer);

  return result;
}

esp_err_t Display::drawBitmap(int x, int y, int width, int height,
                              const void *pixels) {
  if (!initialized_) {
    return ESP_ERR_INVALID_STATE;
  }

  if (pixels == nullptr || x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT ||
      width <= 0 || height <= 0 || width > WIDTH - x || height > HEIGHT - y) {
    return ESP_ERR_INVALID_ARG;
  }

  const size_t transferSize = width * height * sizeof(uint16_t);

  if (transferSize > BUFFER_SIZE) {
    return ESP_ERR_INVALID_SIZE;
  }

  const esp_err_t result =
      esp_lcd_panel_draw_bitmap(panel_, x, y, x + width, y + height, pixels);

  if (result != ESP_OK) {
    return result;
  }

  // Wait until DMA has finished reading
  // the supplied pixel buffer.
  xSemaphoreTake(transferDone, portMAX_DELAY);

  return ESP_OK;
}

} // namespace commander
