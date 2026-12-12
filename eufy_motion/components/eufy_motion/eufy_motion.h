#pragma once
#include "esphome/core/component.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/number/number.h"
#include "esphome/components/switch/switch.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/smart_display/plugin_api.h"
#include <string>

namespace esphome::eufy_motion {

class SnapshotCard;

// The plugin: it watches the motion sensor of plugin.yaml in the screen's own loop (on_interval), so it sees motion on
// any page and in standby. On motion, with alerts on and outside the quiet hours, it wakes the screen and, after the
// snapshot delay, opens the "snapshot" card for the camera; the card closes itself after the alert's seconds. A tile
// ("camera") shows the camera's latest snapshot and when it last saw motion.
class EufyMotion : public Component, public tessera::Plugin {
 public:
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
  void on_interval(uint32_t now_ms) override;
  bool settings(tessera::SettingsPage &page) override;
  void on_standby(bool dark) override;
  void on_cards_closed() override;

  void set_camera(const char *entity) { camera_ = entity; }
  void set_motion(binary_sensor::BinarySensor *s) { motion_ = s; }
  void set_camera_name(text_sensor::TextSensor *s) { camera_name_ = s; }
  void set_alerts(switch_::Switch *s) { alerts_ = s; }
  void set_quiet(switch_::Switch *s) { quiet_ = s; }
  void set_quiet_from(number::Number *n) { quiet_from_ = n; }
  void set_quiet_until(number::Number *n) { quiet_until_ = n; }
  void set_seconds(number::Number *n) { seconds_ = n; }
  void set_delay(number::Number *n) { delay_ = n; }
  void set_status(text_sensor::TextSensor *s) { status_ = s; }

  // The motion sensor turned on (its on_press in plugin.yaml).
  void motion_seen();
  // The "Eufy test alert" button: the alert now, past the quiet hours and the cooldown.
  void test_alert();
  // What happened, in the log and in "Eufy motion status".
  void report(const std::string &what);

  // The camera of plugin.yaml (the input chosen when the plugin was added).
  const std::string &camera() const { return camera_; }
  // "Motion at Driveway": the card's title, from the camera's name in Home Assistant.
  std::string title() const;
  // When the motion sensor last turned on, in seconds since 1970; 0 for not since the screen started.
  uint32_t last_motion() const { return last_motion_; }
  // Whether it is within the quiet hours now.
  bool quiet_now() const;

  // The card that is open, and whether motion opened it (then it closes by itself).
  SnapshotCard *card_ = nullptr;
  bool card_by_motion_ = false;
  bool opening_by_motion_ = false;
  uint32_t card_opened_ms_ = 0;

 protected:
  void alert(uint32_t now_ms);
  void open_snapshot();
  static int value(number::Number *n, int fallback) {
    return n && n->has_state() ? static_cast<int>(n->state + 0.5f) : fallback;
  }

  std::string camera_;
  binary_sensor::BinarySensor *motion_{};
  text_sensor::TextSensor *camera_name_{};
  switch_::Switch *alerts_{}, *quiet_{};
  number::Number *quiet_from_{}, *quiet_until_{}, *seconds_{}, *delay_{};
  text_sensor::TextSensor *status_{};

  bool pending_ = false;                   // motion seen, the card waits for the snapshot delay
  uint32_t pending_ms_ = 0;
  bool alerted_ = false;                   // an alert went out, for the cooldown
  uint32_t alerted_ms_ = 0;
  uint32_t last_motion_ = 0;
};

}  // namespace esphome::eufy_motion
