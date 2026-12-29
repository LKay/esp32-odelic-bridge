#pragma once
#include <esp_partition.h>

// Board-specific hardware that has to be set up before the radios start. Currently the antenna
// switch of boards such as the XIAO ESP32C6; does nothing when no switch pins are configured.
void board_init();

// Where the Zigbee network is stored, or nullptr. Also found under the label older Matter and MQTT installs have at the
// same place ("fctry", which no firmware used), so those can switch to Zigbee with an update file.
const esp_partition_t *board_zigbee_partition();
