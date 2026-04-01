/** @file  min_heap.h
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 * DO NOT CHANGE CONTENTS
 */
#ifndef MIN_HEAP_H_
#define MIN_HEAP_H_

// ==============================================================================================
// Includes

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// ==============================================================================================
// Structures

/**
 * Heap header.
 */
typedef struct {
/** current capacity of the heap */
    int capacity;
/** number of values in the heap */
    int count;
/** pointer to array of data values */
    int *values;
} min_heap;

//==================================================================================
// Prototypes

/**
 * Initializes a heap structure.
 *
 * @param capacity - maximum number of values in heap array
 * @return - pointer to a heap
 */
min_heap* min_heap_initialize(int capacity);

/**
 * Frees heap memory.
 *
 * @param source - pointer to a heap
 */
void min_heap_free(min_heap **source);

/**
 * Create a heap from an array of values. Heap capacity must be
 * large enough to hold all values in array.
 *
 * @param source - pointer to a heap
 * @param values - array of values to insert into heap
 * @param count - number of values in values array
 * @return - true if all values added to source, false otherwise
 */
bool min_heap_heapify(min_heap *source, const int *values, int count);

/**
 * Determines if source is empty.
 *
 * @param source - pointer to a heap
 * @return - true if source is empty, false otherwise
 */
bool min_heap_empty(const min_heap *source);

/**
 * Determines if source is full, i.e. count == capacity
 *
 * @param source - pointer to a heap
 * @return - true if source is full, false otherwise
 */
bool min_heap_full(const min_heap *source);

/**
 * Returns the number of values in source.
 *
 * @param source - pointer to a heap
 * @return - number of values in source
 */
int min_heap_count(const min_heap *source);

/**
 * Adds a value to source. Must not exceed capacity of heap.
 *
 * @param source - pointer to a heap
 * @param value - the value to add to source
 * @return - true if value inserted, false otherwise (capacity exceeded)
 */
bool min_heap_insert(min_heap *source, const int value);

/**
 * Returns the value in the root of source, source is unchanged.
 *
 * @param source - pointer to a heap
 * @param value - the peeked value
 * @return - true if value peeked, false otherwise (heap is empty)
 */
bool min_heap_peek(const min_heap *source, int *value);

/**
 * Removes and returns the value in the root of source.
 *
 * @param source - pointer to a heap
 * @param value - the removed value
 * @return - true if value removed, false otherwise (heap is empty)
 */
bool min_heap_remove(min_heap *source, int *value);

/**
 * Determines if a heap is valid: i.e. all values are >= parent
 * values.
 *
 * @param source - pointer to heap
 * @return - true if heap is valid, false otherwise
 */
bool min_heap_valid(const min_heap *source);

/**
 * Remove the smallest value from source and inserts a new value.
 * source count does not change.
 *
 * @param source - pointer to a heap
 * @param replacement - value to add to source
 * @param value - the replaced value
 * @return - true if root value replace, false otherwise (heap is empty)
 */
bool min_heap_replace(min_heap *source, int replacement, int *value);

/**
 * Sorts an array of integers. count cannot exceed the capacity
 * of the heap.
 *
 * @param values - array of values to sort
 * @param count - number of values in values
 */
void min_heap_sort(int *values, int count);

/**
 * Prints the elements in source in level order.
 * (For testing only).
 *
 * @param source - pointer to a heap
 */
void min_heap_print(const min_heap *source);

#endif /* MIN_HEAP_H_ */
