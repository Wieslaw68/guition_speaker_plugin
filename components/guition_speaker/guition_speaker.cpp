#include "guition_speaker.h"
#include <algorithm>
#include <cmath>
#include "esphome/core/hal.h"
#include "esphome/components/smart_display/live_view.h"
#include "esphome/components/smart_display/kept_sound.h"
#include "esphome/components/smart_display/module_doorbell.h"
#include "esphome/components/smart_display/volume_lift.h"

namespace esphome::guition_speaker {
using tessera::Font;
namespace ui = tessera::ui;
namespace mp = media_player;
namespace ta = tessera::audio;

// A local tile: one large volume reading, a short status, and four large touch targets.
class SpeakerTile : public tessera::Tile {
 public:
  explicit SpeakerTile(GuitionSpeaker *plugin) : plugin_(plugin) {}
  void create(const tessera::TileContext &c) override {
    w_ = c.width;
    h_ = c.height;
    title_ = ui::label(c.parent, Font::TITLE);
    ui::set_text(title_, plugin_->text("name"));
    value_ = ui::value(c.parent, Font::VALUE);
    status_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    const int gap = ui::mm(2);
    key_h_ = std::min(ui::mm(10), h_ / 5);
    key_y_ = h_ - 2*key_h_ - gap;
    key_w_ = (w_ - gap) / 2;
    for (int i = 0; i < 4; ++i) {
      key_x_[i] = (i % 2) * (key_w_ + gap);
      key_ys_[i] = key_y_ + (i / 2) * (key_h_ + gap);
      keys_[i] = ui::block(c.parent, theme::TRACK);
      lv_obj_set_pos(keys_[i], key_x_[i], key_ys_[i]);
      lv_obj_set_size(keys_[i], key_w_, key_h_);
      ui::takes_taps(keys_[i]);
      labels_[i] = ui::label(keys_[i], Font::BODY_LARGE);
    }
    paint();
  }
  void on_state(JsonObjectConst) override { paint(); }
  void on_tick(uint32_t) override { paint(); }
  void on_theme() override { paint(); }
  bool tap_repeats() override { return true; }
  void on_tap() override {
    const auto p = tessera::tap_point();
    for (int i = 0; i < 4; ++i) {
      if (p.x < key_x_[i] || p.x >= key_x_[i] + key_w_ ||
          p.y < key_ys_[i] || p.y >= key_ys_[i] + key_h_) continue;
      if (i == 0) plugin_->set_volume(plugin_->volume() - 5);
      else if (i == 1) plugin_->set_volume(plugin_->volume() + 5);
      else if (i == 2) plugin_->set_muted(!plugin_->muted());
      else plugin_->test_sound();
      paint();
      return;
    }
  }
 private:
  void paint() {
    if (!title_) return;
    const int top = ui::put(title_, 0, 0, w_);
    const int status_y = key_y_ - ui::line_height(Font::BODY) - ui::mm(2);
    const int number_y = top + ui::mm(1);
    const std::string number = std::to_string(plugin_->volume());
    ui::set_value_font(value_, ui::fit(number, w_, std::max(1, status_y - number_y), "%"));
    ui::set_value(value_, number, "%");
    ui::put(value_, 0, number_y);
    ui::set_text(status_, plugin_->status());
    ui::put(status_, 0, status_y, w_);
    const char *words[]{"−", "+", plugin_->text(plugin_->muted() ? "unmute" : "mute"), plugin_->text("test")};
    for (int i = 0; i < 4; ++i) {
      lv_obj_set_style_bg_color(keys_[i], ui::color(theme::TRACK), 0);
      ui::set_color(labels_[i], theme::INK);
      ui::set_font(labels_[i], ui::text_width(words[i], Font::BODY_LARGE) <= key_w_ - ui::mm(3)
                     ? Font::BODY_LARGE : Font::BODY);
      ui::set_text(labels_[i], words[i]);
      lv_obj_set_width(labels_[i], key_w_ - ui::mm(2));
      lv_obj_set_style_text_align(labels_[i], LV_TEXT_ALIGN_CENTER, 0);
      lv_obj_align(labels_[i], LV_ALIGN_CENTER, 0, 0);
    }
  }
  GuitionSpeaker *plugin_;
  int w_{}, h_{}, key_y_{}, key_h_{}, key_w_{};
  int key_x_[4]{}, key_ys_[4]{};
  lv_obj_t *title_{}, *value_{}, *status_{}, *keys_[4]{}, *labels_[4]{};
};

void GuitionSpeaker::setup() {
  add_tile("speaker", [this] { return new SpeakerTile(this); });
}
void GuitionSpeaker::on_ready() {
  // The graph uses the same stream and boot bindings as the 0.4.140 shared audio feature,
  // without a microphone or a BOOT_AUDIO substitution. Start I2S quietly and leave its clock running.
  live_view::bind_speaker(music_);
  kept_sound::bind_speaker(speaker_);
#ifdef SD_MOD_DOORBELL
  runtime_tiles::doorbell::bind_speaker(speaker_);
#endif
  volume_lift::the().bind([this] { return output_->get_volume(); },
                         [this](float v) { output_->set_volume(v); });
  volume_lift::low() = 0.08163265f;
  volume_lift::high() = 1.0f;
  output_->set_audio_stream_info(audio::AudioStreamInfo(16, 1, 48000));
  output_->start();
}
int GuitionSpeaker::volume() const {
  if (!player_ || !std::isfinite(player_->volume)) return 0;
  return std::clamp(static_cast<int>(std::lround(player_->volume * 100)), 0, 100);
}
bool GuitionSpeaker::muted() const { return player_ && player_->is_muted(); }
void GuitionSpeaker::set_volume(int value) {
  if (player_) player_->make_call().set_volume(std::clamp(value, 0, 100) / 100.0f).perform();
}
void GuitionSpeaker::set_muted(bool value) {
  if (player_) player_->make_call().set_command(value ? mp::MEDIA_PLAYER_COMMAND_MUTE : mp::MEDIA_PLAYER_COMMAND_UNMUTE).perform();
}
void GuitionSpeaker::claim_media() {
  if (!player_) return;
  if (!ta::claim(ta::Side::OUT, ta::Role::MEDIA, 0, [this] {
        player_->make_call().set_command(mp::MEDIA_PLAYER_COMMAND_PAUSE).perform();
      })) player_->make_call().set_command(mp::MEDIA_PLAYER_COMMAND_PAUSE).perform();
}
void GuitionSpeaker::release_media() { ta::release(ta::Side::OUT, ta::Role::MEDIA); }
void GuitionSpeaker::test_sound() {
  test_at_ = millis();
  // A test never unmutes, raises the volume, or interrupts media/announcements.
  if (muted() || volume() == 0) test_status_ = "test_muted";
  else if (!player_ || player_->state == mp::MEDIA_PLAYER_STATE_PLAYING ||
           player_->state == mp::MEDIA_PLAYER_STATE_ANNOUNCING || ta::held(ta::Side::OUT)) test_status_ = "test_busy";
  else {
    sounds_.play(test_);
    test_status_ = "test_sent";
  }
}
const char *GuitionSpeaker::status() const {
  if (test_status_ && millis() - test_at_ < 3000) return text(test_status_);
  if (muted() || volume() == 0) return text("muted");
  if (player_ && player_->state == mp::MEDIA_PLAYER_STATE_PLAYING) return text("playing");
  if (player_ && player_->state == mp::MEDIA_PLAYER_STATE_ANNOUNCING) return text("announcing");
  if (player_ && player_->state == mp::MEDIA_PLAYER_STATE_PAUSED) return text("paused");
  return text("ready");
}
bool GuitionSpeaker::settings(tessera::SettingsPage &page) {
  page.icon = "\U000F04C3";
  page.number(text("volume"), 0, 100, 5, "%", [this] { return volume(); }, [this](int v) { set_volume(v); });
  page.toggle(text("muted"), [this] { return muted(); }, [this](bool v) { set_muted(v); });
  page.action(text("test"), "\U000F057E", [this] { test_sound(); });
  return true;
}
}  // namespace esphome::guition_speaker
