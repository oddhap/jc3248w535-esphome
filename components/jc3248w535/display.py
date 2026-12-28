import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import display
from esphome.const import CONF_ID, CONF_LAMBDA

from . import jc3248w535_ns

try:
    from esphome.components.esp32 import include_builtin_idf_component
except ImportError:  # Older ESPHome versions build every ESP-IDF component

    def include_builtin_idf_component(name):
        pass


CODEOWNERS = ["@oddhap"]

JC3248W535 = jc3248w535_ns.class_("JC3248W535", display.DisplayBuffer)

CONFIG_SCHEMA = (
    display.FULL_DISPLAY_SCHEMA.extend(
        {
            cv.GenerateID(): cv.declare_id(JC3248W535),
        }
    )
    .extend(cv.polling_component_schema("1s"))
)


async def to_code(config):
    # ESPHome leaves these out of the build unless a component asks for them
    for name in ("esp_lcd", "esp_driver_ledc", "esp_driver_spi"):
        include_builtin_idf_component(name)

    var = cg.new_Pvariable(config[CONF_ID])
    await display.register_display(var, config)

    if CONF_LAMBDA in config:
        lambda_ = await cg.process_lambda(
            config[CONF_LAMBDA], [(display.DisplayRef, "it")], return_type=cg.void
        )
        cg.add(var.set_writer(lambda_))
