#pragma once
#include "esphome/core/component.h"
#include "esphome/components/media_player/media_player.h"
#include "esphome/components/speaker/speaker.h"
#include "esphome/components/smart_display/plugin_api.h"
#include "esphome/components/smart_display/plugin_sound.h"

namespace esphome::guition_speaker {
class GuitionSpeaker : public Component, public tessera::Plugin {
 public:
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
  void on_ready() override;
  void loop() override { sounds_.loop(); }
  void before_update() override { sounds_.stop(); }
  bool settings(tessera::SettingsPage &page) override;

  void set_player(media_player::MediaPlayer *p) { player_ = p; }
  void set_speaker(speaker::Speaker *p) { speaker_ = p; sounds_.set_speaker(p); }
  void set_output(speaker::Speaker *p) { output_ = p; }
  void set_music(speaker::Speaker *p) { music_ = p; }
  void set_test_sound(tessera::Sound s) { test_ = s; }

  int volume() const;
  bool muted() const;
  void set_volume(int value);
  void set_muted(bool value);
  void test_sound();
  const char *status() const;
  void claim_media();
  void release_media();

 private:
  media_player::MediaPlayer *player_{};
  speaker::Speaker *speaker_{}, *output_{}, *music_{};
  tessera::Sound test_;
  tessera::SoundPlayer sounds_;
  const char *test_status_{};
  uint32_t test_at_{};
};
}  // namespace esphome::guition_speaker
