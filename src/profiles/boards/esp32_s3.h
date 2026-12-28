#ifndef ECOSENSE_PROFILES_BOARDS_ESP32_S3_H
#define ECOSENSE_PROFILES_BOARDS_ESP32_S3_H

#include "core/BoardProfile.h"

namespace EcoProfiles {
inline BoardProfile ESP32S3() {
  return BoardProfile("ESP32-S3 chip datasheet", 66200UL, 240UL, 66200UL, 66200UL, false,
                      "ESP32-S3 series datasheet v2.2 chip currents, not a development-board measurement. Modem-sleep, 240 MHz, both cores running 32-bit accesses, peripheral clocks off: 66.2 mA. The same row with 128-bit accesses is 91.7 mA and is not used here. Sensor-read and process reuse this modem-sleep row. sleepCurrent_uA stores the light-sleep value, 240 uA, because the runtime timer sleep enters light sleep. Deep-sleep, RTC memory on and RTC peripherals off: 7 uA; 8 uA if RTC peripherals stay on. An 8 MB octal 3.3 V PSRAM adds about 140 uA in light-sleep. EXT0, EXT1, touch, and ULP exist. USB and the board regulator are not included.",
                      EcoProfileConfidence::DATASHEET, false, false);
}
}

#endif
