// The one light all fixtures make up, as the three firmwares and the web page see it: state from the BLE readbacks,
// commands to every configured fixture.
#pragma once
#include "group.h"

struct LightStatus {
  bool known, on, busy;
};

// Records a BLE readback and returns the group's state. Called from the BLE worker task.
odelic::Group light_update(size_t slot, bool reachable, const odelic::protocol::Status &actual);
odelic::Group light_group();
LightStatus light_status();  // safe from any task; unknown in setup mode, where nothing reads the fixtures
void light_set(bool on);     // safe from any task, never blocks
