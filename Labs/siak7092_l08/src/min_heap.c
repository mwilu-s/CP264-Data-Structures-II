/** @file  min_heap.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-03-13
 *
 * -------------------------------------
 */
#include "min_heap.h"

//==================================================================================
// Local Functions

/**
 * Swaps two data values.
 *
 * @param a pointer to data.
 * @param b pointer to data.
 */
static void heap_swap(int *a, int *b) {
	int temp = *a;
	*a = *b;
	*b = temp;
	return;
}

/**
 * Moves the last value in source until it is in its correct location
 * in source.
 *
 * @param source - pointer to a heap
 */
static void heapify_up(min_heap *source) {

	// your code here

	int index = source->count - 1;

	while (index > 0) {
		int index2 = (index - 1) / 2;

		if (source->values[index] < source->values[index2]) {
			heap_swap(&source->values[index], &source->values[index2]);
			index = index2;
		} else {
			break;
		}
	}
}

/**
 * Moves a value down source to its correct position.
 *
 * @param source - pointer to a heap
 */
static void heapify_down(min_heap *source) {

	// your code here

	int index = 0;

	while (true) {
		int min = index;
		int left = 2 * index + 1;
		int right = 2 * index + 2;

		if (left < source->count
				&& source->values[left] < source->values[min]) {
			min = left;
		}
		if (right < source->count
				&& source->values[right] < source->values[min]) {
			min = right;
		}

		if (min != index) {
			heap_swap(&source->values[index], &source->values[min]);
			index = min;

		} else {

			break;
		}
	}

}

//==================================================================================
// Functions

min_heap* min_heap_initialize(int capacity) {
// Allocate memory to the heap header
	min_heap *source = malloc(sizeof *source);

	if (source) {
		source->values = malloc(capacity * sizeof *source->values);

		if (source->values) {
			source->capacity = capacity;
			source->count = 0;
		} else {
			// if we cannot allocate memory for the values, free the header
			free(source);
			source = NULL;
		}
	}
// returns NULL if malloc fails
	return source;
}

void min_heap_free(min_heap **source) {

// your code here

	if (source != NULL && *source != NULL) {
		free((*source)->values);
		(*source)->values = NULL;
		free(*source);
		*source = NULL;
	}
}

bool min_heap_heapify(min_heap *source, const int *values, int count) {

// your code here

	if (source == NULL || values == NULL || count > source->capacity) {
		return false;
	}

	source->count = 0;

	for (int loop = 0; loop < count; loop++) {
		source->values[source->count] = values[loop];
		source->count++;
		heapify_up(source);
	}

	return true;
}

bool min_heap_empty(const min_heap *source) {

// your code here

	return source->count == 0;
}

bool min_heap_full(const min_heap *source) {

// your code here

	return source->count == source->capacity;
}

int min_heap_count(const min_heap *source) {

// your code here

	return source->count;
}

bool min_heap_insert(min_heap *source, const int value) {

// your code here

	if (min_heap_full(source)) {
		return false;
	}

	source->values[source->count] = value;
	source->count++;
	heapify_up(source);

	return true;
}

bool min_heap_peek(const min_heap *source, int *value) {

// your code here

	if (min_heap_empty(source)) {
		return false;
	}

	*value = source->values[0];

	return true;
}

bool min_heap_remove(min_heap *source, int *value) {

// your code here

	if (min_heap_empty(source)) {
		return false;
	}

	*value = source->values[0];
	source->count--;

	if (source->count > 0) {
		source->values[0] = source->values[source->count];
		heapify_down(source);
	}

	return true;
}

bool min_heap_valid(const min_heap *source) {

// your code here

	for (int loop = 0; loop < source->count; loop++) {
		int left = 2 * loop + 1;
		int right = 2 * loop + 2;

		if (left < source->count
				&& source->values[left] < source->values[loop]) {
			return false;
		}
		if (right < source->count
				&& source->values[right] < source->values[loop]) {
			return false;
		}

	}

	return true;
}

bool min_heap_replace(min_heap *source, int replacement, int *value) {

// your code here
	if (min_heap_empty(source)) {
		return false;
	}

	*value = source->values[0];
	source->values[0] = replacement;
	heapify_down(source);

	return true;
}

void min_heap_sort(int *values, int count) {

// your code here

	min_heap *source = min_heap_initialize(count);

	if (source != NULL) {
		min_heap_heapify(source, values, count);
		for (int loop = 0; loop < count; loop++) {
			min_heap_remove(source, &values[loop]);

		}

		min_heap_free(&source);
	}

}

// for testing
void min_heap_print(const min_heap *source) {
	printf("capacity: %d, count: %d\nvalues: {", source->capacity,
			source->count);

	for (int i = 0; i < source->count; i++) {
		printf("%d, ", source->values[i]);
	}
	printf("}\n");
	return;
}
