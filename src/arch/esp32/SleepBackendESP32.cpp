#include "arch/esp32/SleepBackendESP32.h"

#if defined(ARDUINO_ARCH_ESP32)
#include <esp_sleep.h>
#if defined(__has_include)
#  if __has_include(<esp_idf_version.h>)
#    include <esp_idf_version.h>
#  endif
#endif

// Timer sleep is the common path. The wakeup-cause enum exists on every
// target, including causes a given chip cannot use. ESP32-C3 has no EXT0,
// EXT1, touch, or ULP. Its deep-sleep pin wake is GPIO0-GPIO5 through
// esp_deep_sleep_enable_gpio_wakeup() on ESP-IDF 5.x, or
// esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown() on ESP-IDF 6,
// which this backend does not arm.
// ESP32-S3 keeps EXT0, EXT1, touch, and ULP. Callers enable only the
// sources their chip actually has.
//
// ESP-IDF 6 (Arduino-ESP32 4.x) deprecates esp_sleep_get_wakeup_cause()
// because it keeps only one source. esp_sleep_get_wakeup_causes() returns
// a bitmap: bit N is set when enum value N is active. Test bits with the
// enum symbol. Do not compare the raw uint32_t to the enum. IDF 4.4 and
// 5.x only have the single-cause function.

#if defined(ESP_IDF_VERSION) && ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(6, 0, 0)
namespace {

const char* nameFromCauseBits(uint32_t causes) {
  // UNDEFINED is enum 0. ALL is not a wakeup source. Neither is a named cause.
  causes &= ~(1UL << static_cast<unsigned>(ESP_SLEEP_WAKEUP_UNDEFINED));
  causes &= ~(1UL << static_cast<unsigned>(ESP_SLEEP_WAKEUP_ALL));
  if (causes == 0) {
    return "undefined";
  }

  const char* found = 0;
  unsigned hits = 0;
  uint32_t known = 0;
  const struct {
    unsigned cause;
    const char* name;
  } table[] = {
    {ESP_SLEEP_WAKEUP_TIMER, "timer"},
    {ESP_SLEEP_WAKEUP_EXT0, "ext0"},
    {ESP_SLEEP_WAKEUP_EXT1, "ext1"},
    {ESP_SLEEP_WAKEUP_TOUCHPAD, "touchpad"},
    {ESP_SLEEP_WAKEUP_ULP, "ulp"},
    {ESP_SLEEP_WAKEUP_GPIO, "gpio"},
    {ESP_SLEEP_WAKEUP_UART, "uart"},
    {ESP_SLEEP_WAKEUP_UART1, "uart"},
  };
  const unsigned count = sizeof(table) / sizeof(table[0]);
  for (unsigned i = 0; i < count; ++i) {
    const uint32_t mask = 1UL << table[i].cause;
    known |= mask;
    if (causes & mask) {
      found = table[i].name;
      ++hits;
    }
  }
  if ((causes & ~known) != 0) {
    return hits == 0 ? "other" : "multiple";
  }
  if (hits == 1) {
    return found;
  }
  return "multiple";
}

}  // namespace
#endif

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
#if defined(ESP_IDF_VERSION) && ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(6, 0, 0)
  return nameFromCauseBits(esp_sleep_get_wakeup_causes());
#else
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
#endif
}
#endif
