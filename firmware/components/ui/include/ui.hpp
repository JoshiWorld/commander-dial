
#pragma once

#include <cstdint>

#include "lvgl.h"

namespace commander {

class UI final {
public:
  UI() = default;

  UI(const UI &) = delete;
  UI &operator=(const UI &) = delete;

  void initialize();

  void setLife(int32_t life);

private:
  void createBackground();
  void createDecoration();
  void createLifeCounter();
  void createFooter();

  lv_obj_t *screen_ = nullptr;
  lv_obj_t *lifeLabel_ = nullptr;

  bool initialized_ = false;
};

} // namespace commander
