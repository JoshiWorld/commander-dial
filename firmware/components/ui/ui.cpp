
#include "ui.hpp"
#include "theme.hpp"

#include <cinttypes>

namespace commander {

void UI::initialize() {
  if (initialized_) {
    return;
  }

  screen_ = lv_screen_active();

  createBackground();
  createDecoration();
  createLifeCounter();
  createFooter();

  initialized_ = true;

  setLife(40);
}

void UI::createBackground() {
  lv_obj_remove_style_all(screen_);

  lv_obj_set_style_bg_color(screen_, lv_color_hex(theme::BACKGROUND), 0);

  lv_obj_set_style_bg_opa(screen_, LV_OPA_COVER, 0);

  lv_obj_remove_flag(screen_, LV_OBJ_FLAG_SCROLLABLE);
}

void UI::createDecoration() {
  lv_obj_t *ring = lv_obj_create(screen_);

  lv_obj_remove_style_all(ring);

  lv_obj_set_size(ring, 222, 222);

  lv_obj_set_style_radius(ring, LV_RADIUS_CIRCLE, 0);

  lv_obj_set_style_border_width(ring, 2, 0);

  lv_obj_set_style_border_color(ring, lv_color_hex(theme::BORDER), 0);

  lv_obj_set_style_border_opa(ring, LV_OPA_COVER, 0);

  lv_obj_set_style_bg_opa(ring, LV_OPA_TRANSP, 0);

  lv_obj_remove_flag(ring, static_cast<lv_obj_flag_t>(LV_OBJ_FLAG_CLICKABLE |
                                                     LV_OBJ_FLAG_SCROLLABLE));

  lv_obj_center(ring);

  lv_obj_t *arc = lv_arc_create(screen_);

  lv_obj_remove_style_all(arc);

  lv_obj_set_size(arc, 222, 222);

  lv_arc_set_rotation(arc, 0);

  lv_arc_set_bg_angles(arc, 200, 340);

  lv_arc_set_range(arc, 0, 100);
  lv_arc_set_value(arc, 100);

  lv_obj_set_style_arc_width(arc, 4, LV_PART_INDICATOR);

  lv_obj_set_style_arc_color(arc, lv_color_hex(theme::PRIMARY),
                             LV_PART_INDICATOR);

  lv_obj_set_style_arc_opa(arc, LV_OPA_COVER, LV_PART_INDICATOR);

  lv_obj_set_style_arc_rounded(arc, true, LV_PART_INDICATOR);

  lv_obj_remove_style(arc, nullptr, LV_PART_KNOB);

  lv_obj_remove_flag(arc, static_cast<lv_obj_flag_t>(LV_OBJ_FLAG_CLICKABLE |
                                                    LV_OBJ_FLAG_SCROLLABLE));

  lv_obj_center(arc);
}

void UI::createLifeCounter() {
  lv_obj_t *title = lv_label_create(screen_);

  lv_label_set_text(title, "LIFE TOTAL");

  lv_obj_set_style_text_font(title, &lv_font_montserrat_16, 0);

  lv_obj_set_style_text_color(title, lv_color_hex(theme::TEXT_SECONDARY), 0);

  lv_obj_set_style_text_letter_space(title, 2, 0);

  lv_obj_align(title, LV_ALIGN_CENTER, 0, -53);

  lifeLabel_ = lv_label_create(screen_);

  lv_obj_set_style_text_font(lifeLabel_, &lv_font_montserrat_48, 0);

  lv_obj_set_style_text_color(lifeLabel_, lv_color_hex(theme::TEXT_PRIMARY), 0);

  lv_obj_set_width(lifeLabel_, 190);

  lv_obj_set_style_text_align(lifeLabel_, LV_TEXT_ALIGN_CENTER, 0);

  lv_label_set_long_mode(lifeLabel_, LV_LABEL_LONG_CLIP);

  lv_obj_align(lifeLabel_, LV_ALIGN_CENTER, 0, -2);
}

void UI::createFooter() {
  lv_obj_t *footer = lv_label_create(screen_);

  lv_label_set_text(footer, "COMMANDER DIAL");

  lv_obj_set_style_text_font(footer, &lv_font_montserrat_14, 0);

  lv_obj_set_style_text_color(footer, lv_color_hex(theme::PRIMARY), 0);

  lv_obj_set_style_text_letter_space(footer, 1, 0);

  lv_obj_align(footer, LV_ALIGN_CENTER, 0, 48);

  lv_obj_t *version = lv_label_create(screen_);

  lv_label_set_text(version, "V0.2.0");

  lv_obj_set_style_text_font(version, &lv_font_montserrat_14, 0);

  lv_obj_set_style_text_color(version, lv_color_hex(theme::TEXT_SECONDARY), 0);

  lv_obj_align(version, LV_ALIGN_CENTER, 0, 70);
}

void UI::setLife(int32_t life) {
  if (lifeLabel_ == nullptr) {
    return;
  }

  lv_label_set_text_fmt(lifeLabel_, "%" PRId32, life);

  const uint32_t color = life <= 10 ? theme::DANGER : theme::TEXT_PRIMARY;

  lv_obj_set_style_text_color(lifeLabel_, lv_color_hex(color), 0);

  lv_obj_align(lifeLabel_, LV_ALIGN_CENTER, 0, -2);
}

} // namespace commander
