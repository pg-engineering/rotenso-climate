#pragma once

namespace esphome {
namespace switch_ {

class Switch {
 public:
  void turn_on() { this->write_state(true); }
  void turn_off() { this->write_state(false); }
  void publish_state(bool value) { this->state = value; }
  bool state{false};

 protected:
  virtual void write_state(bool state) = 0;
};

}  // namespace switch_
}  // namespace esphome
