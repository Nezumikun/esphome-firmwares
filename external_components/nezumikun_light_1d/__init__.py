import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import light
from esphome.components.light import AddressableLightState
from esphome.const import CONF_ID, CONF_LIGHT_ID

AUTO_LOAD = ['light']

nezumikun_light_1d_ns = cg.esphome_ns.namespace("nezumikun_light_1d")
NezumikunLight1DComponent = nezumikun_light_1d_ns.class_("NezumikunLight1DComponent", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(NezumikunLight1DComponent),
        cv.Required(CONF_LIGHT_ID): cv.use_id(AddressableLightState),
    }
).extend(cv.COMPONENT_SCHEMA)

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    light_state = await cg.get_variable(config[CONF_LIGHT_ID])
    cg.add(var.set_strip(light_state))
    
