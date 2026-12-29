#include "light.h"
#include <esp_timer.h>
#include "config.h"
#include "odelic_ble.h"

static odelic::GroupTracker<MAX_FIXTURES> s_group;
static std::mutex s_mutex;  // guards s_toggle
static odelic::Toggle s_toggle;

static uint32_t now_ms() { return static_cast<uint32_t>(esp_timer_get_time() / 1000); }

static bool busy(const odelic::Group &group) {
  std::lock_guard<std::mutex> lock(s_mutex);
  return s_toggle.busy(group, now_ms());
}

odelic::Group light_update(size_t slot, bool reachable, const odelic::protocol::Status &actual) {
  const odelic::Group group = s_group.update(slot, reachable, actual, fixture_configured);
  busy(group);  // ends a command as soon as its state is read, whether or not the page is polling
  return group;
}

odelic::Group light_group() { return s_group.current(fixture_configured); }

std::string light_json() {
  const odelic::Group group = light_group();
  return odelic::light_json(group, busy(group));
}

static void command_all(odelic::Field field, uint8_t value) {
  for (size_t slot = 0; slot < MAX_FIXTURES; slot++)
    if (g_config.fixtures[slot].used)
      odelic::ble_command(slot, field, value);
}

void light_set(bool on) {
  {
    std::lock_guard<std::mutex> lock(s_mutex);
    s_toggle = {true, on, now_ms()};
  }
  command_all(odelic::Field::ON, on ? 1 : 0);
}

void light_set_brightness(uint8_t level) { command_all(odelic::Field::LEVEL, level); }
void light_set_color(uint8_t step) { command_all(odelic::Field::COLOR, step); }
