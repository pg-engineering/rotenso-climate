#pragma once

#include <array>
#include <optional>
#include <vector>

#include "esphome/core/component.h"
#include "esphome/components/button/button.h"
#include "esphome/components/climate/climate.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/switch/switch.h"
#include "esphome/components/uart/uart.h"
#include "rotenso_frame_builder.h"
#include "rotenso_fan_select.h"

namespace esphome {
namespace rotenso {

class RotensoClimate;

class RotensoDisplayButton : public button::Button {
 public:
  void set_parent(RotensoClimate *parent, bool display_on) {
    this->parent_ = parent;
    this->display_on_ = display_on;
  }

 protected:
  void press_action() override;
  RotensoClimate *parent_{nullptr};
  bool display_on_{true};
};

class RotensoBeeperSwitch : public switch_::Switch {
 public:
  void set_parent(RotensoClimate *parent) { this->parent_ = parent; }

 protected:
  void write_state(bool state) override;
  RotensoClimate *parent_{nullptr};
};

class RotensoClimate : public climate::Climate, public PollingComponent, public uart::UARTDevice {
 public:
  void setup() override;
  void loop() override;
  void set_vertical_swing_select(RotensoSwingSelect *select) {
    this->vertical_swing_select_ = select;
    select->set_parent(this, true);
  }
  void set_horizontal_swing_select(RotensoSwingSelect *select) {
    this->horizontal_swing_select_ = select;
    select->set_parent(this, false);
  }
  void set_swing_state(bool vertical, const SwingState &state);
  void set_fan_select(RotensoFanSelect *select) {
    this->fan_select_ = select;
    select->set_parent(this);
  }
  bool set_fan_state(FanMode state);
  FanMode get_fan_state() const { return this->fan_state_; }
  void set_display_off_button(RotensoDisplayButton *button) {
    this->display_off_button_ = button;
    button->set_parent(this, false);
  }
  void set_display_on_button(RotensoDisplayButton *button) {
    this->display_on_button_ = button;
    button->set_parent(this, true);
  }
  void set_display_state(bool state) { this->pending_control_.display_on = state; }
  void set_beeper_switch(RotensoBeeperSwitch *beeper) {
    this->beeper_switch_ = beeper;
    beeper->set_parent(this);
  }
  void set_beeper_state(bool state) { this->pending_control_.beeper_on = state; }
  SwingState get_swing_state(bool vertical) const {
    return vertical ? this->vertical_swing_ : this->horizontal_swing_;
  }

 protected:
  climate::ClimateTraits traits() override;
  void control(const climate::ClimateCall &call) override;
  void update() override;

  void send_heartbeat();
  void send_control();
  void parse_uart_response();
  void process_rx_buffer();
  void handle_frame(const std::vector<uint8_t> &frame);
  climate::ClimateMode get_desired_mode() const;
  SwingState get_desired_swing_state(bool vertical) const;

  struct PendingControl {
    bool has_mode{false};
    bool has_temperature{false};
    bool has_fan_mode{false};
    bool has_preset{false};
    bool has_vertical_swing{false};
    bool has_horizontal_swing{false};
    climate::ClimateMode mode{climate::CLIMATE_MODE_OFF};
    float temperature{0};
    climate::ClimateFanMode fan_mode{climate::CLIMATE_FAN_AUTO};
    uint8_t fan_speed_code{0xFF};
    climate::ClimatePreset preset{climate::CLIMATE_PRESET_NONE};
    SwingState vertical_swing;
    SwingState horizontal_swing;
    std::optional<bool> display_on;
    std::optional<bool> beeper_on;

    bool any() const {
      return has_mode || has_temperature || has_fan_mode || has_preset || has_vertical_swing || has_horizontal_swing ||
             display_on.has_value() || beeper_on.has_value();
    }
  };

  enum class Request : uint8_t { NONE, HEARTBEAT, CONTROL };

  uint32_t last_heartbeat_{0};
  uint32_t last_bus_activity_{0};
  uint32_t last_rx_byte_{0};
  uint32_t request_started_{0};
  bool have_state_{false};
  bool need_status_refresh_{true};
  bool force_heartbeat_{true};
  Request request_{Request::NONE};
  uint8_t control_retries_{0};
  PendingControl pending_control_;
  PendingControl in_flight_control_;
  SwingState vertical_swing_;
  SwingState horizontal_swing_;
  FanMode fan_state_{FanMode::UNKNOWN};
  uint8_t fan_speed_code_{0xFF};
  RotensoFanSelect *fan_select_{nullptr};
  RotensoSwingSelect *vertical_swing_select_{nullptr};
  RotensoSwingSelect *horizontal_swing_select_{nullptr};
  RotensoDisplayButton *display_off_button_{nullptr};
  RotensoDisplayButton *display_on_button_{nullptr};
  RotensoBeeperSwitch *beeper_switch_{nullptr};
  bool beeper_on_{true};
  std::array<uint8_t, RotensoFrameBuilder::FRAME_LENGTH> control_frame_{};
  std::vector<uint8_t> rx_buffer_;
};

}  // namespace rotenso
}  // namespace esphome
