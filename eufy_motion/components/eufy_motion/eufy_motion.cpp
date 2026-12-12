#include "eufy_motion.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"
#include <string>

namespace esphome::eufy_motion {

static const char *const TAG = "eufy_motion";

using tessera::Font;
namespace ui = tessera::ui;

// One visitor is one alert: motion within this many milliseconds of an alert wakes nothing again.
static const uint32_t COOLDOWN_MS = 30000;

// The address of a camera's (or image entity's) latest still, as Tessera's own camera tiles show it.
static std::string still_of(const std::string &entity) { return entity.empty() ? std::string() : "camera:" + entity; }

// ---- The card: the snapshot over the width of the glass, and when the motion was ----

class SnapshotCard : public tessera::Card {
 public:
  explicit SnapshotCard(EufyMotion *plugin) : plugin_(plugin) {}
  ~SnapshotCard() override {
    plugin_->report("snapshot closed after " + std::to_string((millis() - plugin_->card_opened_ms_) / 1000) + " s");
    if (plugin_->card_ == this) {
      plugin_->card_ = nullptr;
      plugin_->card_by_motion_ = false;
    }
  }

  void open(const tessera::CardContext &c) override {
    plugin_->card_ = this;
    plugin_->card_by_motion_ = plugin_->opening_by_motion_;
    plugin_->opening_by_motion_ = false;
    plugin_->card_opened_ms_ = millis();
    plugin_->report("snapshot drawn, " + std::to_string(c.width) + "x" + std::to_string(c.height) +
                    (ui::pictures() ? "" : ", this screen shows no pictures"));

    std::string entity = c.entity ? c.entity : "";
    if (entity.empty()) entity = plugin_->camera();
    const int line = ui::line_height(Font::BODY), gap = ui::px(8);

    if (ui::pictures()) {
      place_ = ui::picture(c.parent);
      lv_obj_set_size(place_, c.width, c.height - line - gap);
      lv_obj_set_pos(place_, 0, 0);
      ui::set_picture(place_, still_of(entity), tessera::Fit::CONTAIN);
    }
    when_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    lv_obj_set_width(when_, c.width);
    lv_obj_set_style_text_align(when_, LV_TEXT_ALIGN_CENTER, 0);
    if (place_) {
      lv_obj_set_pos(when_, 0, c.height - line);
    } else {
      lv_obj_set_pos(when_, 0, (c.height - line) / 2);
      missing_ = true;  // a board without pictures: the words say so
    }
  }

  void on_tick(uint32_t epoch) override {
    std::string words;
    if (missing_) {
      words = plugin_->text(place_ ? "no_snapshot" : "no_pictures");
    } else if (plugin_->last_motion()) {
      words = tessera::fill(plugin_->text("seen_at"), "time", tessera::clock_text(plugin_->last_motion()));
    } else {
      words = plugin_->text("tap_to_close");
    }
    ui::set_text(when_, words);
  }

  void on_picture(lv_obj_t *place, tessera::PictureState state) override {
    if (place != place_) return;
    missing_ = state != tessera::PictureState::SHOWN;
    on_tick(tessera::epoch());
  }

  void on_theme() override { ui::set_color(when_, theme::MUTED); }

  // A tap anywhere on the snapshot closes it.
  void on_tap() override { tessera::close_card(); }

 private:
  EufyMotion *plugin_;
  lv_obj_t *place_{}, *when_{};
  bool missing_ = false;
};

// ---- The tile: the camera's latest snapshot, and when it last saw motion ----

class CameraTile : public tessera::Tile {
 public:
  explicit CameraTile(EufyMotion *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &c) override {
    entity_ = roomy::text(std::string(c.entity ? c.entity : ""));
    tile_ = c.tile;
    const int line = ui::line_height(Font::BODY), gap = ui::px(4);
    if (ui::pictures() && !entity_.empty()) {
      place_ = ui::picture(c.parent);
      lv_obj_set_size(place_, c.width, c.height - line - gap);
      lv_obj_set_pos(place_, 0, 0);
    }
    words_ = ui::label(c.parent, Font::BODY, theme::MUTED);
    lv_obj_set_width(words_, c.width);
    lv_obj_set_pos(words_, 0, place_ ? c.height - line : (c.height - line) / 2);
    if (!place_) lv_obj_set_style_text_align(words_, LV_TEXT_ALIGN_CENTER, 0);
  }

  void on_state(JsonObjectConst data) override {
    if (place_) ui::set_picture(place_, still_of(roomy::plain(entity_)), tessera::Fit::COVER);
  }

  void on_tick(uint32_t epoch) override {
    std::string words;
    if (entity_.empty()) {
      words = plugin_->text("choose_camera");
    } else if (!ui::pictures()) {
      words = plugin_->text("no_pictures");
    } else if (roomy::plain(entity_) != plugin_->camera()) {
      words = "";  // another camera than the one the plugin watches: no motion to tell
    } else if (plugin_->last_motion()) {
      words = tessera::fill(plugin_->text("seen_at"), "time", tessera::clock_text(plugin_->last_motion()));
    } else {
      words = plugin_->text("no_motion");
    }
    ui::set_text(words_, words);
  }

  void on_theme() override { ui::set_color(words_, theme::MUTED); }

  // A tap opens the snapshot large, as motion does; it stays until Back or a tap on it.
  void on_tap() override {
    if (entity_.empty()) return;
    tessera::open_card(plugin_->plugin_id(), "snapshot", roomy::plain(entity_), tile_);
  }

 private:
  EufyMotion *plugin_;
  tessera::Text entity_;
  int tile_ = -1;
  lv_obj_t *place_{}, *words_{};
};

// ---- The plugin ----

void EufyMotion::setup() {
  add_tile("camera", [this]() { return new CameraTile(this); });
  add_card("snapshot", [this]() { return new SnapshotCard(this); }, true);
}

std::string EufyMotion::title() const {
  std::string name = camera_name_ && camera_name_->has_state() ? camera_name_->state : "";
  if (name.empty()) {
    const size_t dot = camera_.find('.');
    name = dot == std::string::npos ? camera_ : camera_.substr(dot + 1);
    for (char &ch : name)
      if (ch == '_') ch = ' ';
  }
  return tessera::fill(text("title"), "name", name);
}

bool EufyMotion::quiet_now() const {
  if (!quiet_ || !quiet_->state) return false;
  const uint32_t now = tessera::epoch();
  if (!now) return false;  // the clock is not set yet: better an alert than none
  const int from = value(quiet_from_, 22), until = value(quiet_until_, 7);
  const int hour = tessera::local_time(now).hour;
  if (from == until) return false;
  return from < until ? (hour >= from && hour < until) : (hour >= from || hour < until);
}

void EufyMotion::on_interval(uint32_t now_ms) {
  // The snapshot delay is over: show it.
  if (pending_ && now_ms - pending_ms_ >= static_cast<uint32_t>(value(delay_, 3)) * 1000u) {
    pending_ = false;
    open_snapshot();
  }
  // A card that motion opened closes by itself after the alert's seconds.
  if (card_ && card_by_motion_ && now_ms - card_opened_ms_ >= static_cast<uint32_t>(value(seconds_, 60)) * 1000u) {
    card_by_motion_ = false;
    tessera::close_card();
  }
}

void EufyMotion::report(const std::string &what) {
  const uint32_t now = tessera::epoch();
  const std::string line = (now ? tessera::clock_text(now) + ": " : std::string()) + what;
  ESP_LOGI(TAG, "%s", line.c_str());
  if (status_) status_->publish_state(line);
}

void EufyMotion::motion_seen() {
  const uint32_t now_ms = millis();
  last_motion_ = tessera::epoch();
  tessera::refresh();
  if (!alerts_ || !alerts_->state) return report("motion, skipped: Motion alerts is off");
  if (camera_.empty()) return report("motion, skipped: no camera chosen");
  if (quiet_now()) return report("motion, skipped: quiet hours");
  if (alerted_ && now_ms - alerted_ms_ < COOLDOWN_MS) return report("motion, skipped: within 30 s of the last alert");
  alert(now_ms);
}

void EufyMotion::test_alert() {
  last_motion_ = tessera::epoch();
  alert(millis());
}

void EufyMotion::alert(uint32_t now_ms) {
  alerted_ = true;
  alerted_ms_ = now_ms;
  tessera::wake(this);  // the screen lights at once; the snapshot follows after the delay
  pending_ = true;
  pending_ms_ = now_ms;
  report("motion, screen woken");
}

void EufyMotion::on_standby(bool dark) {
  if (pending_ || card_) report(dark ? "screen went to standby" : "screen woke");
}

void EufyMotion::on_cards_closed() {
  if (card_) report("Tessera closed the cards");
}

void EufyMotion::open_snapshot() {
  opening_by_motion_ = true;
  if (tessera::open_card(plugin_id(), "snapshot", camera_, -1, title())) {
    report("motion, snapshot shown");
  } else {
    opening_by_motion_ = false;
    report("motion, screen woken but the card did not open");
  }
}

bool EufyMotion::settings(tessera::SettingsPage &page) {
  page.icon = "\U000F07AE";  // cctv
  page.toggle(text("alerts"), [this]() { return alerts_ && alerts_->state; },
              [this](bool on) { if (alerts_) { if (on) alerts_->turn_on(); else alerts_->turn_off(); } });
  auto number_row = [this, &page](const char *label, number::Number *n, int low, int high, int step, const char *unit,
                                  int fallback) {
    page.number(text(label), low, high, step, unit, [n, fallback]() { return value(n, fallback); },
                [n](int v) {
                  if (!n) return;
                  auto call = n->make_call();
                  call.set_value(v);
                  call.perform();
                });
  };
  page.toggle(text("quiet"), [this]() { return quiet_ && quiet_->state; },
              [this](bool on) { if (quiet_) { if (on) quiet_->turn_on(); else quiet_->turn_off(); } });
  number_row("quiet_from", quiet_from_, 0, 23, 1, ":00", 22);
  number_row("quiet_until", quiet_until_, 0, 23, 1, ":00", 7);
  number_row("seconds", seconds_, 10, 600, 10, " s", 60);
  number_row("delay", delay_, 0, 20, 1, " s", 3);
  return true;
}

}  // namespace esphome::eufy_motion
