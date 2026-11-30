#pragma once

#include <string>

#include "esphome/components/select/select.h"
#include "rotenso_fan.h"

namespace esphome {
namespace rotenso {

bool fan_mode_from_option(const std::string &option, FanMode &mode);
const char *fan_option_from_mode(FanMode mode);

class RotensoClimate;

class RotensoFanSelect : public select::Select {
 public:
  void set_parent(RotensoClimate *parent) { this->parent_ = parent; }
  void publish_fan_state(FanMode mode);

 protected:
  void control(const std::string &value) override;

 private:
  RotensoClimate *parent_{nullptr};
};

}  // namespace rotenso
}  // namespace esphome
