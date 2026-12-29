// The one light all fixtures make up, as the three firmwares and the web page see it: state from the BLE readbacks,
// commands to every configured fixture.
#pragma once
#include "group.h"

// Records a BLE readback and returns the group's state. Called from the BLE worker task.
odelic::Group light_update(size_t slot, bool reachable, const odelic::protocol::Status &actual);
odelic::Group light_group();
std::string light_json();  // for the web page; unknown in setup mode, where nothing reads the fixtures
// Commands to every configured fixture. Safe from any task, never block.
void light_set(bool on);
void light_set_brightness(uint8_t level);  // 1..20
void light_set_color(uint8_t step);        // 0 (warmest) .. 20
