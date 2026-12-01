import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import uart, climate, select, button, switch
from esphome.const import CONF_ID, CONF_NAME, CONF_UART_ID

CODEOWNERS = ["Pablo"]
DEPENDENCIES  = ["climate", "uart"]
AUTO_LOAD = ["sensor", "select", "button", "switch"]

rotenso_ns = cg.esphome_ns.namespace('rotenso')
RotensoClimate = rotenso_ns.class_('RotensoClimate', climate.Climate, cg.Component, uart.UARTDevice)
RotensoSwingSelect = rotenso_ns.class_('RotensoSwingSelect', select.Select)
RotensoFanSelect = rotenso_ns.class_('RotensoFanSelect', select.Select)
RotensoDisplayButton = rotenso_ns.class_('RotensoDisplayButton', button.Button)
RotensoBeeperSwitch = rotenso_ns.class_('RotensoBeeperSwitch', switch.Switch)

CONF_VERTICAL_SWING_SELECT = "vertical_swing_select"
CONF_HORIZONTAL_SWING_SELECT = "horizontal_swing_select"
CONF_FAN_SELECT = "fan_select"
CONF_DISPLAY_OFF_BUTTON = "display_off_button"
CONF_DISPLAY_ON_BUTTON = "display_on_button"
CONF_BEEPER_SWITCH = "beeper_switch"

POSITION_OPTIONS = ["Stopped"] + [f"Position {i}" for i in range(1, 6)]
VERTICAL_OPTIONS = POSITION_OPTIONS + ["Swing 1-3", "Swing 3-5", "Swing 1-5", "Unknown"]
HORIZONTAL_OPTIONS = POSITION_OPTIONS + ["Swing 1-5", "Swing 1-3", "Swing 2-4", "Swing 3-5", "Unknown"]
FAN_OPTIONS = ["Turbo", "High", "Mid-High", "Mid", "Mid-Low", "Low", "Mute", "Auto", "Unknown"]


def add_entity_defaults(config):
    if not isinstance(config, dict):
        return config
    name = config.get(CONF_NAME) or str(config.get(CONF_ID) or "Rotenso")
    defaults = {
        CONF_VERTICAL_SWING_SELECT: (f"{name} Vertical vane", "mdi:arrow-up-down"),
        CONF_HORIZONTAL_SWING_SELECT: (f"{name} Horizontal vane", "mdi:arrow-left-right"),
        CONF_FAN_SELECT: (f"{name} Fan speed", "mdi:fan"),
        CONF_DISPLAY_OFF_BUTTON: (f"{name} Display off", "mdi:led-off"),
        CONF_DISPLAY_ON_BUTTON: (f"{name} Display on", "mdi:led-on"),
        CONF_BEEPER_SWITCH: (f"{name} Beeper", "mdi:volume-high"),
    }
    for key, (entity_name, icon) in defaults.items():
        entry = config.setdefault(key, {"name": entity_name})
        if isinstance(entry, dict):
            entry.setdefault("icon", icon)
    return config


CONFIG_SCHEMA = cv.All(
    add_entity_defaults,
    climate.climate_schema(RotensoClimate)
    .extend(
        {
            cv.GenerateID(CONF_UART_ID): cv.use_id(uart.UARTComponent),
            cv.Optional(CONF_VERTICAL_SWING_SELECT): select.select_schema(RotensoSwingSelect),
            cv.Optional(CONF_HORIZONTAL_SWING_SELECT): select.select_schema(RotensoSwingSelect),
            cv.Optional(CONF_FAN_SELECT): select.select_schema(RotensoFanSelect),
            cv.Optional(CONF_DISPLAY_OFF_BUTTON): button.button_schema(RotensoDisplayButton),
            cv.Optional(CONF_DISPLAY_ON_BUTTON): button.button_schema(RotensoDisplayButton),
            cv.Optional(CONF_BEEPER_SWITCH): switch.switch_schema(RotensoBeeperSwitch),
        }
    ).extend(cv.COMPONENT_SCHEMA)
)

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await uart.register_uart_device(var, config)
    await climate.register_climate(var, config)
    vertical = await select.new_select(config[CONF_VERTICAL_SWING_SELECT], options=VERTICAL_OPTIONS)
    horizontal = await select.new_select(config[CONF_HORIZONTAL_SWING_SELECT], options=HORIZONTAL_OPTIONS)
    fan = await select.new_select(config[CONF_FAN_SELECT], options=FAN_OPTIONS)
    cg.add(var.set_vertical_swing_select(vertical))
    cg.add(var.set_horizontal_swing_select(horizontal))
    cg.add(var.set_fan_select(fan))
    display_off = await button.new_button(config[CONF_DISPLAY_OFF_BUTTON])
    display_on = await button.new_button(config[CONF_DISPLAY_ON_BUTTON])
    cg.add(var.set_display_off_button(display_off))
    cg.add(var.set_display_on_button(display_on))
    beeper = await switch.new_switch(config[CONF_BEEPER_SWITCH])
    cg.add(var.set_beeper_switch(beeper))

