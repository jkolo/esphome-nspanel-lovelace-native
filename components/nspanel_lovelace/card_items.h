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
  void on_entity_attribute_change(ha_attr_type attr, const psram_string &value) override;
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
  
  void on_entity_attribute_change(ha_attr_type attr, const psram_string &value) override;

  const std::string &get_value() const { return this->value_; }
  // number of decimals for numeric states, -1 = show state as received
  void set_precision(int8_t precision) { this->precision_ = precision; }

  // Set static value override (replaces entity state display)
  void set_value_override(const std::string &value) { this->value_override_ = value; }
  const std::string &get_value_override() const { return this->value_override_; }

  // Set custom action name for script entities
  void set_action_name(const std::string &name) { this->action_name_ = name; }
  const std::string &get_action_name() const { return this->action_name_; }

  // Set status entity for navigate items (tracks another entity's state for icon/color)
  void set_status_entity_id(std::shared_ptr<Entity> entity) { this->status_entity_ = std::move(entity); }
  std::shared_ptr<Entity> get_status_entity() const { return this->status_entity_; }

protected:
  int8_t precision_ = -1;
  std::string value_override_;             // Static value override
  std::string action_name_;                // Custom action label for scripts
  std::shared_ptr<Entity> status_entity_;  // Entity to track for navigate items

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

/*
 * =============== ScreensaverEntityItem ===============
 */

class ScreensaverEntityItem : public EntitiesCardEntityItem {
public:
  using EntitiesCardEntityItem::EntitiesCardEntityItem;

protected:
  // output: ~~icon~iconColor~displayName~value
  std::string &render_(std::string &buffer) override;
};

/*
 * =============== PowerCardItem ===============
 */

class PowerCardItem :
    public CardItem,
    public PageItem_Value {
public:
  PowerCardItem(const std::string &uuid, std::shared_ptr<Entity> entity);
  PowerCardItem(
      const std::string &uuid, std::shared_ptr<Entity> entity,
      const std::string &display_name);

  void accept(PageItemVisitor& visitor) override;

  void on_entity_attribute_change(ha_attr_type attr, const psram_string &value) override;

  int16_t get_speed() const { return this->speed_; }

  // rgb565 grey shown when power == 0; active color comes from icon_color (set via YAML)
  static constexpr uint16_t COLOR_INACTIVE = 33808u; // #808080

protected:
  int16_t speed_ = 0;
  bool is_active_ = false;

  static void state_power_fn(StatefulPageItem *me);
  void set_on_state_callback_(const char *type) override;

  // output: text~entityId~icon~iconColor~displayName~valueStr~speed
  std::string &render_(std::string &buffer) override;
  uint16_t get_render_buffer_reserve_() const override;
};

} // namespace nspanel_lovelace
} // namespace esphome