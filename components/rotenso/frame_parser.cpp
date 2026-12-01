#include "frame_parser.h"
#include "esphome/core/log.h"

namespace esphome {
namespace rotenso {

static const char *const TAG = "rotenso.parser";

ParsedClimateState parse_status(const std::vector<uint8_t> &buffer) {
    ParsedClimateState result;
  
    // The AC uses the same state layout for SET (0x03) and GET (0x04) replies.
    if (buffer.size() != 61 || (buffer[3] != 0x03 && buffer[3] != 0x04)) {
      ESP_LOGW(TAG, "Invalid status packet");
      return result;
    }
  
    uint8_t state_mode_byte = buffer[7];
    result.display_on = (state_mode_byte & 0x20) != 0;

    // Remove the display bit from power/preset decoding by normalizing to the display-on codes.
    uint8_t state_nibble = ((state_mode_byte | 0x20) & 0xF0) >> 4;
    uint8_t mode_nibble = (state_mode_byte & 0x0F);

    //parse climate mode
    if ((state_mode_byte & 0x10) == 0) {
        result.mode = climate::CLIMATE_MODE_OFF;
      } else {
        switch (mode_nibble) {
          case 0x1: result.mode = climate::CLIMATE_MODE_COOL; break;
          case 0x2: result.mode = climate::CLIMATE_MODE_FAN_ONLY;  break;
          case 0x3: result.mode = climate::CLIMATE_MODE_DRY; break;
          case 0x4: result.mode = climate::CLIMATE_MODE_HEAT; break;
          case 0x5: result.mode = climate::CLIMATE_MODE_AUTO; break;
          default: result.mode = climate::CLIMATE_MODE_OFF; break;
        }
      }

      //parse climate preset
      switch (state_nibble) {
        case 0x2: result.preset = esphome::climate::CLIMATE_PRESET_NONE; break; 
        case 0x3: result.preset = esphome::climate::CLIMATE_PRESET_NONE; break;
        case 0x7: result.preset = esphome::climate::CLIMATE_PRESET_ECO; break;
        case 0xB: result.preset = esphome::climate::CLIMATE_PRESET_BOOST; break;
        case 0xF: result.preset = esphome::climate::CLIMATE_PRESET_BOOST; break; // on remote is selected eco + boost but AC works like it was on BOOST
        default: result.preset = esphome::climate::CLIMATE_PRESET_NONE; break;
      }

    // The captured Mute response sets bit 7 here while leaving byte 7 normal.
    if ((buffer[33] & 0x80) && result.preset != climate::CLIMATE_PRESET_BOOST)
      result.preset = climate::CLIMATE_PRESET_ECO;

    //parse fan speed
    uint8_t fan_raw = (buffer[8] >> 4) & 0x0F;
    switch (fan_raw) {
      case 0x8:
        result.fan_mode = climate::CLIMATE_FAN_AUTO;
        result.fan_state = FanMode::AUTO;
        result.fan_speed_code = 0x00;
        break;
      case 0x9:
        result.fan_mode = climate::CLIMATE_FAN_LOW;
        result.fan_state = FanMode::LOW_SPEED;
        result.fan_speed_code = 0x02;
        break;
      case 0xC:
        result.fan_mode = climate::CLIMATE_FAN_LOW;
        result.fan_state = FanMode::MID_LOW;
        result.fan_speed_code = 0x06;
        break;
      case 0xA:
        result.fan_mode = climate::CLIMATE_FAN_MEDIUM;
        result.fan_state = FanMode::MID;
        result.fan_speed_code = 0x03;
        break;
      case 0xD:
        result.fan_mode = climate::CLIMATE_FAN_HIGH;
        result.fan_state = FanMode::MID_HIGH;
        result.fan_speed_code = 0x07;
        break;
      case 0xB:
        result.fan_mode = climate::CLIMATE_FAN_HIGH;
        result.fan_state = FanMode::HIGH_SPEED;
        result.fan_speed_code = 0x05;
        break;
      default: result.fan_mode = climate::CLIMATE_FAN_AUTO; break;
    }
    if (result.fan_state != FanMode::UNKNOWN) {
      if (result.preset == climate::CLIMATE_PRESET_BOOST)
        result.fan_state = FanMode::TURBO;
      else if (buffer[33] & 0x80)
        result.fan_state = FanMode::MUTE;
    }

    // Status byte 10 holds movement flags; bytes 51 and 52 hold range/position.
    result.vertical_swing = {static_cast<uint8_t>(buffer[51] & 0x1F), (buffer[10] & 0x40) != 0};
    result.horizontal_swing = {static_cast<uint8_t>(buffer[52] & 0x3F), (buffer[10] & 0x20) != 0};

    //parse temperature
    uint8_t fan_temp_byte = buffer[8];
    uint8_t temp_decimal_byte = buffer[9];

    // Extract temperature whole part
    uint8_t temp_whole = fan_temp_byte & 0x0F;  // lower 4 bits
    float temperature = 16 + static_cast<float>(temp_whole);

    // Add decimal part
    if ((temp_decimal_byte & 0x0F) == 0x2) {
      temperature += 0.5f;
    }

    result.temperature = temperature;

    result.valid = true;
    return result;
  }

}  // namespace rotenso
}  // namespace esphome
