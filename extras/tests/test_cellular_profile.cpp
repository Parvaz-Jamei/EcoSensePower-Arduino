#include "test_support.h"
#include <EcoSensePower.h>
#include <string.h>

int main() {
  const GenericRadioProfile unset = EcoProfiles::cellular(0UL, 0UL, 0UL, 0UL, 0UL);
  ASSERT_EQ(unset.txCurrent_uA(), 0UL);
  ASSERT_EQ(unset.rxCurrent_uA(), 0UL);
  ASSERT_EQ(unset.sleepCurrent_uA(), 0UL);
  ASSERT_EQ(unset.estimateTxDurationMs(0), 0UL);
  ASSERT_EQ(unset.estimateRxWindowDurationMs(), 0UL);
  ASSERT_TRUE(!unset.expectsRxWindow());
  ASSERT_TRUE(unset.confidence() == EcoProfileConfidence::PLACEHOLDER);

  const GenericRadioProfile set = EcoProfiles::cellular(11UL, 22UL, 33UL, 44UL, 55UL);
  ASSERT_EQ(set.txCurrent_uA(), 11UL);
  ASSERT_EQ(set.rxCurrent_uA(), 22UL);
  ASSERT_EQ(set.sleepCurrent_uA(), 33UL);
  ASSERT_EQ(set.estimateTxDurationMs(0), 44UL);
  ASSERT_EQ(set.estimateRxWindowDurationMs(), 55UL);
  ASSERT_TRUE(set.expectsRxWindow());
  ASSERT_TRUE(set.confidence() == EcoProfileConfidence::PLACEHOLDER);

  const char* notes = EcoProfiles::cellularNotes();
  ASSERT_TRUE(notes != 0 && strstr(notes, "Not a modem driver") != 0);
  return 0;
}
