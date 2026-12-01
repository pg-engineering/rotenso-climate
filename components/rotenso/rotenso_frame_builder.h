#pragma once

#include <array>
#include "esphome/components/climate/climate.h"
#include "rotenso_swing.h"

namespace esphome {
namespace rotenso {

class RotensoFrameBuilder {
 public:
  static constexpr size_t FRAME_LENGTH = 39;

  RotensoFrameBuilder();

  void from_climate_state(climate::ClimateMode mode, float target_temperature,
                          climate::ClimateFanMode fan_mode, climate::ClimatePreset preset,
                          const SwingState &vertical_swing, const SwingState &horizontal_swing,
                          bool display_on = true, bool beeper_on = true);

  std::array<uint8_t, FRAME_LENGTH> build_frame();
  void set_fan_speed_code(uint8_t code);

 private:
  std::array<uint8_t, FRAME_LENGTH> frame_;

  void update_checksum();
  uint8_t encode_mode_preset(climate::ClimateMode mode, climate::ClimatePreset preset);
  void encode_temperature(float temp_c);
  void set_fan_speed(climate::ClimateFanMode fan_mode);

};

}  // namespace rotenso
}  // namespace esphome
