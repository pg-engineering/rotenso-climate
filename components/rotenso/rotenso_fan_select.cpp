#include "rotenso_fan_select.h"

#include "rotenso.h"
#include "esphome/core/log.h"

namespace esphome {
namespace rotenso {

static const char *const TAG = "rotenso.fan";

struct FanOption {
  const char *name;
  FanMode mode;
};

static const FanOption FAN_OPTIONS[] = {
    {"Turbo", FanMode::TURBO}, {"High", FanMode::HIGH_SPEED}, {"Mid-High", FanMode::MID_HIGH},
    {"Mid", FanMode::MID}, {"Mid-Low", FanMode::MID_LOW}, {"Low", FanMode::LOW_SPEED},
    {"Mute", FanMode::MUTE}, {"Auto", FanMode::AUTO},
};

bool fan_mode_from_option(const std::string &option, FanMode &mode) {
  for (const auto &item : FAN_OPTIONS) {
    if (option == item.name) {
      mode = item.mode;
      return true;
    }
  }
  return false;
}

const char *fan_option_from_mode(FanMode mode) {
  for (const auto &item : FAN_OPTIONS) {
    if (mode == item.mode) return item.name;
  }
  return "Unknown";
}

void RotensoFanSelect::publish_fan_state(FanMode mode) {
  this->publish_state(fan_option_from_mode(mode));
}

void RotensoFanSelect::control(const std::string &value) {
  if (this->parent_ == nullptr) return;
  FanMode mode;
  if (!fan_mode_from_option(value, mode)) {
    ESP_LOGW(TAG, "Cannot select '%s'; it only indicates an unrecognized AC state", value.c_str());
    this->publish_fan_state(this->parent_->get_fan_state());
    return;
  }
  if (!this->parent_->set_fan_state(mode))
    this->publish_fan_state(this->parent_->get_fan_state());
}

}  // namespace rotenso
}  // namespace esphome
