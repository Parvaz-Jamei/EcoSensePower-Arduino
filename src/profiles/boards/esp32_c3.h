#ifndef ECOSENSE_PROFILES_BOARDS_ESP32_C3_H
#define ECOSENSE_PROFILES_BOARDS_ESP32_C3_H

#include "core/BoardProfile.h"

namespace EcoProfiles {
inline BoardProfile ESP32C3() {
  return BoardProfile("ESP32-C3 chip datasheet", 23000UL, 130UL, 23000UL, 23000UL, false,
                      "ESP32-C3 series datasheet chip currents, not a development-board measurement. Modem-sleep, 160 MHz CPU running, peripheral clocks off: 23 mA. Sensor-read and process reuse this modem-sleep row. sleepCurrent_uA stores the light-sleep value, 130 uA, because the runtime timer sleep enters light sleep. Deep-sleep with RTC timer and RTC memory: 5 uA. No EXT0, EXT1, touch, or ULP. Deep-sleep GPIO wake is GPIO0-GPIO5 only. USB-Serial/JTAG, the regulator, and LEDs are not included.",
                      EcoProfileConfidence::DATASHEET, false, false);
}
}

#endif
