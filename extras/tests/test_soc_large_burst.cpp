#include "test_support.h"
#include <EcoSensePower.h>
#include <math.h>

static float readValue() { return 1.0f; }
static uint32_t burstTxMs(size_t payloadBytes) { (void)payloadBytes; return 10000UL; }

static float consumedFromSoc(float socPercent, uint32_t capacity_mAh) {
  return (100.0f - socPercent) * (float)capacity_mAh / 100.0f;
}

int main() {
  const BatteryProfile pack = BatteryProfile::LiFePO4Parallel(1500UL, 2UL);
  ASSERT_EQ(pack.capacity_mAh, 3000UL);

  // 2,000,000 uA for 10,000 ms is 20,000,000 uA*s = 5.5556 mAh.
  const float burst_mAh = (2000000.0f * 10000.0f) / 3600000000.0f;
  ASSERT_TRUE(burst_mAh > 5.55f && burst_mAh < 5.56f);

  SoCTracker direct;
  direct.battery(pack).initialSocPercent(100.0f);
  direct.debitMilliAmpHours(burst_mAh);
  ASSERT_TRUE(direct.hasCoulombEvidence());
  const float directConsumed = consumedFromSoc(direct.socPercent(), pack.capacity_mAh);
  ASSERT_TRUE(fabsf(directConsumed - burst_mAh) < 0.01f);

  // Ignored inputs leave the ledger untouched.
  SoCTracker guarded;
  guarded.battery(pack).initialSocPercent(100.0f);
  guarded.debitMilliAmpHours(0.0f);
  guarded.debitMilliAmpHours(-3.0f);
  guarded.debitMilliAmpHours(NAN);
  guarded.debitMilliAmpHours(INFINITY);
  ASSERT_TRUE(!guarded.hasCoulombEvidence());
  ASSERT_TRUE(fabsf(guarded.socPercent() - 100.0f) < 0.001f);

  // Existing debit(current, duration) keeps its meaning.
  SoCTracker legacy;
  legacy.battery(pack).initialSocPercent(100.0f).debit(1000UL, 3600000UL);
  ASSERT_TRUE(fabsf(consumedFromSoc(legacy.socPercent(), pack.capacity_mAh) - 1.0f) < 0.001f);

  // Runtime path: one cellular transmit burst, board currents zero, no RX window.
  GenericRadioProfile radio = EcoProfiles::cellular(2000000UL, 0UL, 0UL, 10000UL, 0UL);
  // The default TX estimate adds the payload byte count to the fixed duration.
  radio.estimatedTxDurationMs(burstTxMs);
  BoardProfile board("zero-current test board", 0UL, 0UL, 0UL, 0UL, false,
                     "Test board with zero currents.", EcoProfileConfidence::PLACEHOLDER, false, false);
  EcoSensePower node;
  node.battery(pack).board(board).radio(&radio);
  node.socTracker().initialSocPercent(100.0f);
  node.sensor("burst")
      .read(readValue)
      .minIntervalMs(EcoTime::minutes(1))
      .maxIntervalMs(EcoTime::minutes(10));
  node.onReport([](const EcoReport&) {});
  node.begin();
  node.loop();

  const float tx_mJ = node.ledger().cycleEnergyForState(EcoEnergyState::RADIO_TX);
  const float cycle_mJ = node.ledger().cycleEnergyMilliJoules();
  const float expected_mAh = cycle_mJ / (pack.nominalVoltageV * 3600.0f);
  const float consumed = consumedFromSoc(node.socTracker().socPercent(), pack.capacity_mAh);
  printf("[soc large burst] tx_mJ=%.3f cycle_mJ=%.3f expected_mAh=%.4f consumed_mAh=%.4f soc=%.4f\n",
         tx_mJ, cycle_mJ, expected_mAh, consumed, node.socTracker().socPercent());
  ASSERT_TRUE(tx_mJ > 0.0f);
  ASSERT_TRUE(fabsf(cycle_mJ - tx_mJ) < 0.01f);
  ASSERT_TRUE(expected_mAh > 5.55f && expected_mAh < 5.56f);
  // The old uint32_t uA*ms clamp stopped at 4,294,967,295 / 3.6e9 = 1.193 mAh.
  ASSERT_TRUE(consumed > 1.5f);
  ASSERT_TRUE(fabsf(consumed - expected_mAh) < 0.01f);
  return 0;
}
