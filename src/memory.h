#ifndef clox_memory_h
#define clox_memory_h

#include "common.h"

#define GROW_CAPACITY(capacity) (((capacity) < 8) ? 8 : (capacity) * 2)

#define GROW_ARRAY(type, pointer, oldCount, newCount)                          \
  (type *)reallocate(pointer, sizeof(type) * (oldCount),                       \
                     sizeof(type) * (newCount))

#define FREE_ARRAY(type, pointer, oldCount)                                    \
  reallocate(pointer, sizeof(type) * (oldCount), 0)

/**Will handle all memory allocations for this program
 *
 * Cases:
 * old=0, new=x -> allocate new block
 * old=x, new=0 -> free allocation
 * old=x, new=y -> reallocate existing
 *
 * @param {pointer} pointer of the allocated block
 * @param {oldSize} size of the old allocation
 * @param {newSize} size of hte new allocation
 * @return {void}
 */
void *reallocate(void *pointer, size_t oldSize, size_t newSize);

#endif
