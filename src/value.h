// this is for the 'constant pool' - literals
#ifndef clox_value_h
#define clox_value_h

#include "common.h"

typedef double Value;

/**
 * int count;
 * int capacity;
 * Value *value;
 */
typedef struct {
  int count;
  int capacity;
  Value *values;
} ValueArray;

/**
 * @param {array} array that we want to initialise
 * @return {void}
 */
void initValueArray(ValueArray *array);
/**
 * @param {array} array that we want to free
 * @return {void}
 */
void freeValueArray(ValueArray *array);
/**
 * @param {array} pointer to the array we are writing a value to
 * @param {value} value to be added
 * @return {void}
 */
void writeValueArray(ValueArray *array, Value value);
/**
 * @param {value} value to be printed
 * @return {void}
 */
void printValue(Value value);

#endif
