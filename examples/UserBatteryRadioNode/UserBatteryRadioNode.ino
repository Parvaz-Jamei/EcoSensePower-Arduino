/*
  EcoSensePower UserBatteryRadioNode.

  Public energy model only. Not a modem driver, fuel gauge, or a measured
  board profile. Fill the constants from your own hardware. Leave a current
  at 0 until you have measured it. measured stays false until then.

  Parallel cells keep one-cell voltage. kCell_mAh is one cell. kCells is the
  count. LiFePO4Parallel multiplies them and stores 0 if the product does not
  fit in uint32. LiFePO4 stays on a flat curve, so voltage alone is a weak
  state of charge; set kInitialSocPercent when you know it.

  The runtime debits SoC from these currents each cycle. Do not also call
  SoCTracker::debit() for the same interval.
*/

#include <EcoSensePower.h>

static const uint32_t kCell_mAh = 0;
static const uint32_t kCells = 2;
static const float kInitialSocPercent = -1.0f;
static const bool kUsePackVoltage = false;

static const uint32_t kMcuActive_uA = 0;
static const uint32_t kMcuSleep_uA = 0;  // Include the modem idle/eDRX/PSM sleep current between reports here.
static const uint32_t kMcuSensorRead_uA = 0;
static const uint32_t kMcuProcess_uA = 0;
static const bool kMcuCurrentsMeasured = false;

static const uint32_t kRadioTx_uA = 0;
static const uint32_t kRadioRx_uA = 0;
static const uint32_t kRadioSleep_uA = 0;
static const uint32_t kRadioTxDuration_ms = 0;
static const uint32_t kRadioRxWindow_ms = 0;

EcoSensePower node;
GenericRadioProfile radio = EcoProfiles::cellular(kRadioTx_uA, kRadioRx_uA, kRadioSleep_uA,
                                                  kRadioTxDuration_ms, kRadioRxWindow_ms);

static float readPackVoltageV() {
  return 0.0f;
}

void setup() {
  Serial.begin(115200);

  const bool measured = kMcuCurrentsMeasured;
  BoardProfile board("user board",
                     kMcuActive_uA,
                     kMcuSleep_uA,
                     kMcuSensorRead_uA,
                     kMcuProcess_uA,
                     measured,
                     "User-supplied currents. Not a library measurement.",
                     measured ? EcoProfileConfidence::MEASURED : EcoProfileConfidence::PLACEHOLDER,
                     false,
                     false);

  node.battery(BatteryProfile::LiFePO4Parallel(kCell_mAh, kCells))
      .board(board)
      .radio(&radio);

  if (kInitialSocPercent >= 0.0f) {
    node.socTracker().initialSocPercent(kInitialSocPercent);
  }
  if (kUsePackVoltage) {
    node.socTracker().voltageReader(readPackVoltageV);
  }

#if defined(ARDUINO_ARCH_ESP32)
  node.guard("radios-off-before-sleep")
      .esp32Wireless(true)
      .onSleep([]() {
      });
#endif

  node.sensor("node")
      .read([]() -> float { return 0.0f; })
      .minIntervalMs(EcoTime::minutes(1))
      .maxIntervalMs(EcoTime::minutes(10));

  node.onReport([](const EcoReport& report) {
    Serial.println(report.toText());
  });

  node.begin();
}

void loop() {
  node.loop();
}
