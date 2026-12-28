#include "arch/esp32/SleepBackendESP32.h"

#if defined(ARDUINO_ARCH_ESP32)
#include <esp_sleep.h>

// Timer sleep is the common path. IDF 4.4 and 5.x define the wakeup-cause
// enum on every target, including causes a given chip cannot use.
// ESP32-C3 has no EXT0, EXT1, touch, or ULP. Its deep-sleep pin wake is
// GPIO0-GPIO5 through esp_deep_sleep_enable_gpio_wakeup(), which this
// backend does not arm. ESP32-S3 keeps EXT0, EXT1, touch, and ULP.
// Callers enable only the sources their chip actually has.

Esp32SleepBackend::Esp32SleepBackend() {}

void Esp32SleepBackend::lightSleepFor(uint32_t ms) {
  if (ms == 0) {
    return;
  }
  esp_sleep_enable_timer_wakeup((uint64_t)ms * 1000ULL);
  esp_light_sleep_start();
}

void Esp32SleepBackend::deepSleepFor(uint32_t ms) {
  if (ms == 0) {
    return;
  }
  esp_sleep_enable_timer_wakeup((uint64_t)ms * 1000ULL);
  esp_deep_sleep_start();
}

const char* Esp32SleepBackend::name() const {
#if defined(CONFIG_IDF_TARGET_ESP32C3)
  return "esp32-c3-timer-sleep-v1";
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  return "esp32-s3-timer-sleep-v1";
#else
  return "esp32-timer-sleep-v1";
#endif
}

bool Esp32SleepBackend::isRealSleep() const {
  return true;
}

const char* Esp32SleepBackend::wakeCauseName() const {
  switch (esp_sleep_get_wakeup_cause()) {
    case ESP_SLEEP_WAKEUP_TIMER: return "timer";
    case ESP_SLEEP_WAKEUP_EXT0: return "ext0";
    case ESP_SLEEP_WAKEUP_EXT1: return "ext1";
    case ESP_SLEEP_WAKEUP_TOUCHPAD: return "touchpad";
    case ESP_SLEEP_WAKEUP_ULP: return "ulp";
    case ESP_SLEEP_WAKEUP_GPIO: return "gpio";
    case ESP_SLEEP_WAKEUP_UART: return "uart";
    case ESP_SLEEP_WAKEUP_UNDEFINED: return "undefined";
    default: return "other";
  }
}
#endif
