#pragma once

#include "esphome/core/component.h"
#include "esphome/components/number/number.h"

namespace esphome {
namespace nspanel_lovelace {

// Forward declaration
class NSPanelLovelace;

class DisplayActiveBrightnessNumber : public number::Number, public Component {
 public:
  void set_parent(NSPanelLovelace *parent) { this->parent_ = parent; }
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA - 1.0f; }
  void dump_config() override;

 protected:
  void control(float value) override;
  NSPanelLovelace *parent_{nullptr};
};

class DisplayInactiveBrightnessNumber : public number::Number, public Component {
 public:
  void set_parent(NSPanelLovelace *parent) { this->parent_ = parent; }
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA - 1.0f; }
  void dump_config() override;

 protected:
  void control(float value) override;
  NSPanelLovelace *parent_{nullptr};
};

}  // namespace nspanel_lovelace
}  // namespace esphome
