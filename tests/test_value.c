#include "test.h"
#include "value.h"

void testValue(void) {
  ValueArray array;

  initValueArray(&array);
  CHECK(array.count == 0);
  CHECK(array.capacity == 0);
  CHECK(array.values == NULL);

  writeValueArray(&array, 1.5);
  CHECK(array.count == 1);
  CHECK(array.capacity == 8); // GROW_CAPACITY floor
  CHECK(array.values[0] == 1.5);

  // fill past the first capacity to force a grow
  for (int i = 1; i < 9; i++) {
    writeValueArray(&array, (Value)i);
  }
  CHECK(array.count == 9);
  CHECK(array.capacity == 16);
  CHECK(array.values[8] == 8.0);

  freeValueArray(&array);
  CHECK(array.count == 0);
  CHECK(array.capacity == 0);
  CHECK(array.values == NULL);
}
