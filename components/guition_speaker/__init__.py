"""Local control of the Guition audio graph using Tessera's plugin API."""
from pathlib import Path

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import media_player, smart_display, speaker
from esphome.const import CONF_ID

DEPENDENCIES = ["smart_display", "media_player", "speaker"]
TEST = Path(__file__).parent / "sounds" / "test.wav"
ns = cg.esphome_ns.namespace("guition_speaker")
GuitionSpeaker = ns.class_("GuitionSpeaker", cg.Component)


def check_sound(config):
    smart_display.read_sound(TEST)
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema({
        cv.GenerateID(): cv.declare_id(GuitionSpeaker),
        cv.Required("player"): cv.use_id(media_player.MediaPlayer),
        cv.Required("speaker"): cv.use_id(speaker.Speaker),
        cv.Required("output"): cv.use_id(speaker.Speaker),
        cv.Required("music"): cv.use_id(speaker.Speaker),
    }).extend(cv.COMPONENT_SCHEMA),
    check_sound,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await smart_display.register_plugin(var, __file__)
    cg.add(var.set_player(await cg.get_variable(config["player"])))
    cg.add(var.set_speaker(await cg.get_variable(config["speaker"])))
    cg.add(var.set_output(await cg.get_variable(config["output"])))
    cg.add(var.set_music(await cg.get_variable(config["music"])))
    cg.add(var.set_test_sound(smart_display.sound(config[CONF_ID], "test", TEST)))
