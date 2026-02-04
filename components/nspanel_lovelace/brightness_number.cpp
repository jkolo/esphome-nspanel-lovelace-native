#include "brightness_number.h"
#include "nspanel_lovelace.h"
#include "esphome/core/log.h"

namespace esphome {
namespace nspanel_lovelace {

static const char *const TAG = "nspanel_lovelace.number";

// DisplayActiveBrightnessNumber

void DisplayActiveBrightnessNumber::setup() {
  if (this->parent_ == nullptr) {
    ESP_LOGE(TAG, "Parent not set for DisplayActiveBrightnessNumber");
    return;
  }
  float value = this->parent_->get_display_active_dim();
  this->publish_state(value);
}

void DisplayActiveBrightnessNumber::control(float value) {
  if (this->parent_ == nullptr) {
    return;
  }
  uint8_t brightness = static_cast<uint8_t>(value);
  this->parent_->set_display_active_dim(brightness);
  this->publish_state(value);
}

void DisplayActiveBrightnessNumber::dump_config() {
  LOG_NUMBER("", "NSPanel Display Active Brightness", this);
}

// DisplayInactiveBrightnessNumber

void DisplayInactiveBrightnessNumber::setup() {
  if (this->parent_ == nullptr) {
    ESP_LOGE(TAG, "Parent not set for DisplayInactiveBrightnessNumber");
    return;
  }
  float value = this->parent_->get_display_inactive_dim();
  this->publish_state(value);
}

void DisplayInactiveBrightnessNumber::control(float value) {
  if (this->parent_ == nullptr) {
    return;
  }
  uint8_t brightness = static_cast<uint8_t>(value);
  this->parent_->set_display_inactive_dim(brightness);
  this->publish_state(value);
}

void DisplayInactiveBrightnessNumber::dump_config() {
  LOG_NUMBER("", "NSPanel Display Inactive Brightness", this);
}

}  // namespace nspanel_lovelace
}  // namespace esphome
