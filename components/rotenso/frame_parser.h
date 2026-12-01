#pragma once

#include <vector>
#include "esphome/components/climate/climate.h"
#include "rotenso_swing.h"
#include "rotenso_fan.h"

namespace esphome {
namespace rotenso {

struct ParsedClimateState {
    bool valid = false;
    bool display_on = false;
    esphome::climate::ClimateMode mode;
    esphome::climate::ClimateFanMode fan_mode;
    FanMode fan_state{FanMode::UNKNOWN};
    uint8_t fan_speed_code{0xFF};
    float temperature;
    esphome::climate::ClimatePreset preset = esphome::climate::CLIMATE_PRESET_NONE;
    SwingState vertical_swing;
    SwingState horizontal_swing;
};
      

ParsedClimateState parse_status(const std::vector<uint8_t> &buffer);

}  // namespace rotenso
}  // namespace esphome
