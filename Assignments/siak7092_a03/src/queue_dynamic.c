/** @file  queue_dynamic.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-02-21
 *
 * -------------------------------------
 */
#include "queue_dynamic.h"

// ==============================================================================================
// Functions

static bool queue_resize(queue_dynamic *source, int new_cap) {

	data_type *temp_queue = malloc(sizeof(data_type) * new_cap);
	if (temp_queue == NULL) {
		return false;
	}

	// Copy elements in queue order
	for (int loop = 0; loop < source->count; loop++) {
		int index = (source->front + loop) % source->capacity;
		data_copy(&temp_queue[loop], &source->items[index]);
	}

	free(source->items);
	source->items = temp_queue;

	source->capacity = new_cap;
	source->front = (source->count == 0) ? -1 : 0;
	source->rear = source->count;

	return true;
}

bool queue_initialize(queue_dynamic *source, int capacity) {

	// your code here

	if (capacity <= 0) {
		capacity = QUEUE_INIT_CAPACITY;
	}

	source->items = malloc(sizeof(data_type) * capacity);

	if (source->items == NULL) {
		return false;
	}

	source->capacity = capacity;
	source->count = 0;
	source->front = -1;
	source->rear = 0;

	return true;
}

void queue_destroy(queue_dynamic *source) {

	// your code here

	if (source->items != NULL) {

		free(source->items);
		source->items = NULL;
	}

	source->capacity = 0;
	source->count = 0;
	source->front = -1;
	source->rear = 0;
}

bool queue_empty(const queue_dynamic *source) {

	// your code here

	return source->count == 0;
}

int queue_count(const queue_dynamic *source) {

	// your code here

	return source->count;
}

bool queue_insert(queue_dynamic *source, const data_type *item) {

	// your code here

	if (source->count == source->capacity) {
		int new_cap = 2 * source->capacity + 1;
		if (!queue_resize(source, new_cap)) {
			return false;
		}
	}

	if (source->count == 0) {

		source->front = 0;
		source->rear = 0;
	}

	data_copy(&source->items[source->rear], item);
	source->rear = (source->rear + 1) % source->capacity;
	source->count++;

	return true;
}

bool queue_peek(const queue_dynamic *source, data_type *item) {

	// your code here

	if (queue_empty(source)) {
		return false;
	}

	data_copy(item, &source->items[source->front]);

	return true;
}

bool queue_remove(queue_dynamic *source, data_type *item) {

	// your code here

	if (queue_empty(source)) {
		return false;
	}

	data_copy(item, &source->items[source->front]);
	source->front = (source->front + 1) % source->capacity;
	source->count--;

	if (source->count == 0) {
		source->front = -1;
		source->rear = 0;
	}

	return true;
}

bool queue_equal(const queue_dynamic *target, const queue_dynamic *source) {

	// your code here

	if (target->count != source->count) {
		return false;
	}

	for (int loop = 0; loop < source->count; loop++) {
		int i1 = (source->front + loop) % source->capacity;
		int i2 = (target->front + loop) % target->capacity;

		if (data_compare(&source->items[i1], &target->items[i2]) != 0) {
			return false;
		}
	}

	return true;
}

bool queue_copy(queue_dynamic *target, const queue_dynamic *source) {

	// your code here
	queue_destroy(target);

	if (!queue_initialize(target, source->capacity)) {
		return false;
	}

	for (int loop = 0; loop < source->count; loop++) {
		int i = (source->front + loop) % source->capacity;
		data_copy(&target->items[loop], &source->items[i]);
	}

	target->count = source->count;
	target->front = (source->count == 0) ? -1 : 0;
	target->rear = source->count;

	return true;
}

void queue_print(const queue_dynamic *source) {
	char string[200];
	// Walk through queue from front to rear using indexes.
	printf("capacity: %d\n", source->capacity);
	printf("count: %d\n", source->count);
	printf("front: %d\n", source->front);
	printf("rear: %d\n", source->rear);
	printf("  values:\n");
	int temp = source->front;

	for (int i = 0; i < source->count; i++) {
		data_string(string, sizeof string, &(source->items[i]));
		printf("%s\n", string);
		temp = (temp + 1) % source->capacity;
	}
	return;
}
