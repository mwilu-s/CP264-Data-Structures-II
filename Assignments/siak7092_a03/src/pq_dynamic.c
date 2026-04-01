/** @file  pq_dynamic.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, Siak7092@mylaurier.ca
 *
 * @version 2026-02-21
 *
 * -------------------------------------
 */
#include "pq_dynamic.h"

// ==============================================================================================
// Functions

static bool pq_resize(pq_dynamic *source, int new_cap) {

	data_type *temp_queue = realloc(source->items, new_cap * sizeof(data_type));

	if (temp_queue == NULL) {
		return false;
	}

	source->items = temp_queue;
	source->capacity = new_cap;

	return true;
}

bool pq_initialize(pq_dynamic *source, int capacity) {

	// your code here

	if (capacity <= 0) {
		capacity = PQ_INIT_CAPACITY;
	}

	source->items = malloc(sizeof(data_type) * capacity);

	if (source->items == NULL) {
		return false;
	}

	source->capacity = capacity;
	source->count = 0;
	source->first = -1;

	return true;
}

void pq_destroy(pq_dynamic *source) {

	// your code here

	if (source->items != NULL) {
		free(source->items);
		source->items = NULL;
	}

	source->capacity = 0;
	source->count = 0;
	source->first = -1;

}

bool pq_empty(const pq_dynamic *source) {

	// your code here

	return source->count == 0;
}

int pq_count(const pq_dynamic *source) {

	// your code here

	return source->count;
}

bool pq_insert(pq_dynamic *source, const data_type *item) {

	// your code here

	if (source->count == source->capacity) {
		int new_cap = 2 * source->capacity + 1;

		if (!pq_resize(source, new_cap)) {
			return false;
		}
	}

	data_copy(&source->items[source->count], item);

	if (source->first == -1
			|| data_compare(item, &source->items[source->first]) > 0) {
		source->first = source->count;
	}

	source->count++;

	return true;
}

bool pq_peek(const pq_dynamic *source, data_type *item) {

	// your code here

	bool peeked = true;

	if (pq_empty(source)) {
		peeked = false;
		return peeked;
	}

	data_copy(item, &source->items[source->first]);

	return peeked;
}

bool pq_remove(pq_dynamic *source, data_type *item) {

	// your code here

	if (pq_empty(source)) {
		return false;
	}

	data_copy(item, &source->items[source->first]);
	source->count--;

	if (source->count == 0) {
		source->first = -1;
		return true;
	}

	data_copy(&source->items[source->first], &source->items[source->count]);
	source->first = 0;

	for (int loop = 1; loop < source->count; loop++) {
		if (data_compare(&source->items[loop], &source->items[source->first])
				> 0) {
			source->first = loop;
		}
	}

	return true;
}

bool pq_equal(const pq_dynamic *source, const pq_dynamic *target) {

	// your code here

	if (source->count != target->count) {
		return false;
	}

	for (int loop = 0; loop < source->count; loop++) {
		if (data_compare(&source->items[loop], &target->items[loop]) != 0) {
			return false;
		}
	}

	return true;
}

bool pq_copy(pq_dynamic *target, const pq_dynamic *source) {

	// your code here
	pq_destroy(target);

	if (!pq_initialize(target, source->capacity)) {
		return false;
	}

	for (int loop = 0; loop < source->count; loop++) {
		data_copy(&target->items[loop], &source->items[loop]);
	}

	target->count = source->count;
	target->first = source->first;

	return true;
}

void pq_print(const pq_dynamic *source) {
	char string[200];
	printf("capacity: %d\n", source->capacity);
	printf("count: %d\n", source->count);
	printf("first: %d\n", source->first);
	printf("  values:\n");
	// Walk through stack from top to bottom using indexes.
	for (int i = 0; i < source->count; i++) {
		data_string(string, sizeof string, &(source->items[i]));
		printf("%s\n", string);
	}
	return;
}
