#include "test_support.h"
#include <EcoSensePower.h>

int main() {
  const BatteryProfile pack = BatteryProfile::LiFePO4Parallel(1500UL, 2UL);
  ASSERT_EQ(pack.capacity_mAh, 3000UL);
  ASSERT_TRUE(pack.nominalVoltageV > 3.19f && pack.nominalVoltageV < 3.21f);
  ASSERT_TRUE(!pack.measured);
  ASSERT_TRUE(pack.confidence == EcoProfileConfidence::PLACEHOLDER);
  ASSERT_TRUE(pack.chemistry == ECO_BATTERY_LIFEPO4_1S);
  ASSERT_TRUE(pack.name != 0 && pack.notes != 0);

  ASSERT_EQ(BatteryProfile::LiFePO4Parallel(0UL, 2UL).capacity_mAh, 0UL);
  ASSERT_EQ(BatteryProfile::LiFePO4Parallel(1500UL, 0UL).capacity_mAh, 0UL);
  ASSERT_EQ(BatteryProfile::LiFePO4Parallel(0xFFFFFFFFUL, 1UL).capacity_mAh, 0xFFFFFFFFUL);
  ASSERT_EQ(BatteryProfile::LiFePO4Parallel(0x7FFFFFFFUL, 2UL).capacity_mAh, 0xFFFFFFFEUL);
  ASSERT_EQ(BatteryProfile::LiFePO4Parallel(0x80000000UL, 2UL).capacity_mAh, 0UL);

  SoCTracker soc;
  soc.battery(BatteryProfile::LiFePO4Parallel(0UL, 2UL)).initialSocPercent(80.0f).debit(1000UL, 1000UL);
  ASSERT_TRUE(soc.flatCurveWarning());
  ASSERT_TRUE(soc.socPercent() > 79.0f && soc.socPercent() < 81.0f);
  ASSERT_TRUE(soc.estimatedDaysLeft(1000.0f) < 0.0f);
  return 0;
}
