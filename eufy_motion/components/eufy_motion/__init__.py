"""Eufy motion: the ESPHome side. It takes the motion sensor, the camera's name and the settings of plugin.yaml, and
registers the plugin; smart_display.register_plugin() reads the id, version, tile memory and the screen's texts from the
manifest and translations/ beside this folder (docs/FIRMWARE_API.md)."""
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import binary_sensor, number, smart_display, switch, text_sensor
from esphome.const import CONF_ID

DEPENDENCIES = ["smart_display"]

CONF_CAMERA = "camera"
CONF_MOTION = "motion"
CONF_CAMERA_NAME = "camera_name"
CONF_ALERTS = "alerts"
CONF_QUIET = "quiet"
CONF_QUIET_FROM = "quiet_from"
CONF_QUIET_UNTIL = "quiet_until"
CONF_SECONDS = "seconds"
CONF_DELAY = "delay"
CONF_STATUS = "status"

eufy_motion_ns = cg.esphome_ns.namespace("eufy_motion")
EufyMotion = eufy_motion_ns.class_("EufyMotion", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(EufyMotion),
        cv.Required(CONF_CAMERA): cv.entity_id,
        cv.Required(CONF_MOTION): cv.use_id(binary_sensor.BinarySensor),
        cv.Required(CONF_CAMERA_NAME): cv.use_id(text_sensor.TextSensor),
        cv.Required(CONF_ALERTS): cv.use_id(switch.Switch),
        cv.Required(CONF_QUIET): cv.use_id(switch.Switch),
        cv.Required(CONF_QUIET_FROM): cv.use_id(number.Number),
        cv.Required(CONF_QUIET_UNTIL): cv.use_id(number.Number),
        cv.Required(CONF_SECONDS): cv.use_id(number.Number),
        cv.Required(CONF_DELAY): cv.use_id(number.Number),
        cv.Optional(CONF_STATUS): cv.use_id(text_sensor.TextSensor),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await smart_display.register_plugin(var, __file__)
    cg.add(var.set_camera(config[CONF_CAMERA]))
    cg.add(var.set_motion(await cg.get_variable(config[CONF_MOTION])))
    cg.add(var.set_camera_name(await cg.get_variable(config[CONF_CAMERA_NAME])))
    cg.add(var.set_alerts(await cg.get_variable(config[CONF_ALERTS])))
    cg.add(var.set_quiet(await cg.get_variable(config[CONF_QUIET])))
    cg.add(var.set_quiet_from(await cg.get_variable(config[CONF_QUIET_FROM])))
    cg.add(var.set_quiet_until(await cg.get_variable(config[CONF_QUIET_UNTIL])))
    cg.add(var.set_seconds(await cg.get_variable(config[CONF_SECONDS])))
    cg.add(var.set_delay(await cg.get_variable(config[CONF_DELAY])))
    if CONF_STATUS in config:
        cg.add(var.set_status(await cg.get_variable(config[CONF_STATUS])))
