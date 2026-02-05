#pragma once

#include "card_base.h"
#include "entity.h"
#include "page_item_visitor.h"
#include <memory>
#include <stdint.h>
#include <string>

namespace esphome {
namespace nspanel_lovelace {

/*
 * =============== GridCardEntityItem ===============
 */

class GridCardEntityItem :
    public CardItem,
    public PageItem_Value {
public:
  GridCardEntityItem(const std::string &uuid, std::shared_ptr<Entity> entity);
  GridCardEntityItem(
      const std::string &uuid, std::shared_ptr<Entity> entity,
      const std::string &display_name);
  // virtual ~GridCardEntityItem() {}

  void accept(PageItemVisitor& visitor) override;
  void on_entity_attribute_change(ha_attr_type attr, const std::string &value) override;
  const std::string &get_value() const { return this->value_; }

  // Set static value override (replaces entity state display)
  void set_value_override(const std::string &value) { this->value_override_ = value; }
  const std::string &get_value_override() const { return this->value_override_; }

  // Set font for cardGrid (small=7, medium-icon=4, medium=1)
  void set_font(const std::string &font);
  uint8_t get_font_id() const { return this->font_id_; }

protected:
  std::string value_override_;  // Static value override
  uint8_t font_id_ = 255;       // Font ID (255=no override, 0=small, 1=medium-icon, 2=medium)

  static void state_sensor_fn(StatefulPageItem *me);
  void set_on_state_callback_(const char *type) override;
  std::string &render_(std::string &buffer) override;
  uint16_t get_render_buffer_reserve_() const override;
};

/*
 * =============== EntitiesCardEntityItem ===============
 */

class EntitiesCardEntityItem :
    public CardItem,
    public PageItem_Value {
public:
  EntitiesCardEntityItem(const std::string &uuid, std::shared_ptr<Entity> entity);
  EntitiesCardEntityItem(
      const std::string &uuid, std::shared_ptr<Entity> entity,
      const std::string &display_name);
  // virtual ~EntitiesCardEntityItem() {}

  void accept(PageItemVisitor& visitor) override;

  void on_entity_attribute_change(ha_attr_type attr, const std::string &value) override;

  const std::string &get_value() const { return this->value_; }

  // Set static value override (replaces entity state display)
  void set_value_override(const std::string &value) { this->value_override_ = value; }
  const std::string &get_value_override() const { return this->value_override_; }

  // Set custom action name for script entities
  void set_action_name(const std::string &name) { this->action_name_ = name; }
  const std::string &get_action_name() const { return this->action_name_; }

  // Set status entity for navigate items (tracks another entity's state for icon/color)
  void set_status_entity_id(std::shared_ptr<Entity> entity) { this->status_entity_ = std::move(entity); }
  std::shared_ptr<Entity> get_status_entity() const { return this->status_entity_; }

  // Set power flow color for cardPower entities (RGB components)
  void set_power_color(uint8_t r, uint8_t g, uint8_t b);
  bool has_power_color() const { return this->power_color_set_; }
  uint16_t get_power_color() const { return this->power_color_; }

  // Set power flow speed for cardPower entities (-100 to 100)
  void set_power_speed(int8_t speed) { this->power_speed_ = speed; this->power_speed_set_ = true; }
  bool has_power_speed() const { return this->power_speed_set_; }
  int8_t get_power_speed() const { return this->power_speed_; }

protected:
  std::string value_override_;             // Static value override
  std::string action_name_;                // Custom action label for scripts
  std::shared_ptr<Entity> status_entity_;  // Entity to track for navigate items
  uint16_t power_color_ = 0;               // RGB565 color for cardPower
  int8_t power_speed_ = 0;                 // Speed for cardPower animation (-100 to 100)
  bool power_color_set_ = false;           // Whether power_color was explicitly set
  bool power_speed_set_ = false;           // Whether power_speed was explicitly set

  static void state_generic_fn(StatefulPageItem *me);
  static void state_on_off_fn(StatefulPageItem *me);
  static void state_button_fn(StatefulPageItem *me);
  static void state_scene_fn(StatefulPageItem *me);
  static void state_script_fn(StatefulPageItem *me);
  static void state_timer_fn(StatefulPageItem *me);
  static void state_cover_fn(StatefulPageItem *me);
  static void state_climate_fn(StatefulPageItem *me);
  static void state_number_fn(StatefulPageItem *me);
  static void state_lock_fn(StatefulPageItem *me);
  static void state_weather_fn(StatefulPageItem *me);
  static void state_sun_fn(StatefulPageItem *me);
  static void state_vacuum_fn(StatefulPageItem *me);
  static void state_translate_fn(StatefulPageItem *me);

  void set_on_state_callback_(const char *type) override;

  // output: type~internalName~icon~iconColor~displayName~value
  std::string &render_(std::string &buffer) override;
  uint16_t get_render_buffer_reserve_() const override;
};

} // namespace nspanel_lovelace
} // namespace esphome