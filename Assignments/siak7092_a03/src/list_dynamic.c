/** @file  list_dynamic.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-02-21
 *
 * -------------------------------------
 */
#include "list_dynamic.h"

// ==============================================================================================
// Functions

static bool list_resize(list_dynamic *source, int new_cap) {

	data_type *temp_list = realloc(source->items, new_cap * sizeof(data_type));

	if (temp_list == NULL) {
		return false;
	}

	source->items = temp_list;
	source->capacity = new_cap;

	return true;
}

bool list_initialize(list_dynamic *source, int capacity) {

	// your code here
	bool initialisation = true;

	if (capacity <= 0) {
		capacity = LIST_INIT_CAPACITY;
	}

	source->items = malloc(sizeof(data_type) * capacity);

	if (source->items == NULL) {
		initialisation = false;
	}

	source->capacity = capacity;
	source->count = 0;

	return initialisation;
}

void list_destroy(list_dynamic *source) {

	// your code here

	if (source->items != NULL) {
		free(source->items);
		source->items = NULL;
	}

	source->capacity = 0;
	source->count = 0;

}

bool list_empty(const list_dynamic *source) {

	// your code here
	bool empty_list = false;

	if (source->count == 0) {
		empty_list = true;
	}

	return empty_list;
}

int list_count(const list_dynamic *source) {

	// your code here

	return source->count;
}

bool list_append(list_dynamic *source, const data_type *item) {

	// your code here
	bool append_list = true;

	if (source->count == source->capacity) {
		int new_cap = 2 * source->capacity + 1;

		if (!list_resize(source, new_cap)) {
			append_list = false;
			return append_list;
		}
	}

	data_copy(&source->items[source->count], item);
	source->count++;

	return append_list;
}

bool list_insert(list_dynamic *source, const data_type *item, int i) {

	// your code here

	bool insert_list = true;

	if (source->count == source->capacity) {
		int new_cap = 2 * source->capacity + 1;

		if (!list_resize(source, new_cap)) {
			insert_list = false;
			return insert_list;
		}
	}

	if (i < 0) {
		i = 0;
	} else if (i > source->count) {
		i = source->count;
	}

	for (int loop = source->count; loop > i; loop--) {
		data_copy(&source->items[loop], &source->items[loop - 1]);

	}

	data_copy(&source->items[i], item);
	source->count++;

	return insert_list;
}

bool list_peek(const list_dynamic *source, data_type *item) {

	// your code here
	bool peek_list = true;

	if (list_empty(source)) {
		peek_list = false;
		return peek_list;
	}

	data_copy(item, &source->items[0]);

	return peek_list;
}

bool list_key_find(const list_dynamic *source, const data_type *key,
		data_type *item) {

	// your code here
	bool found_key = true;
	int i = list_key_index(source, key);

	if (i == -1) {
		found_key = false;
		return found_key;
	}

	data_copy(item, &source->items[i]);

	return found_key;
}

bool list_key_remove(list_dynamic *source, const data_type *key,
		data_type *item) {

	// your code here
	bool remove_key = true;
	int i = list_key_index(source, key);

	if (i == -1) {
		remove_key = false;
		return remove_key;
	}

	return list_index_remove(source, i, item);
}

int list_key_index(const list_dynamic *source, const data_type *key) {

	// your code here
	int i = -1;
	for (int loop = 0; loop < source->count; loop++) {
		if (data_compare(&source->items[loop], key) == 0) {
			i = loop;
			return i;
		}
	}

	return i;
}

bool list_key_contains(const list_dynamic *source, const data_type *key) {

	// your code here

	return list_key_index(source, key) != -1;
}

int list_key_count(const list_dynamic *source, const data_type *key) {

	// your code here

	int count = 0;

	for (int loop = 0; loop < source->count; loop++) {
		if (data_compare(&source->items[loop], key) == 0) {
			count++;
		}
	}

	return count;
}

bool list_index_remove(list_dynamic *source, int i, data_type *item) {

	// your code here
	bool remove_index = true;

	if (list_empty(source) || i < 0 || i >= source->count) {
		remove_index = false;
		return remove_index;
	}

	data_copy(item, &source->items[i]);

	for (int loop = i; loop < source->count - 1; loop++) {
		data_copy(&source->items[loop], &source->items[loop + 1]);
	}

	source->count--;

	return remove_index;
}

bool list_max(const list_dynamic *source, data_type *item) {

	// your code here

	if (list_empty(source)) {
		return false;
	}

	int i = 0;

	for (int loop = 1; loop < source->count; loop++) {
		if (data_compare(&source->items[loop], &source->items[i]) > 0) {
			i = loop;
		}
	}

	data_copy(item, &source->items[i]);

	return true;
}

bool list_min(const list_dynamic *source, data_type *item) {

	// your code here
	if (list_empty(source)) {
		return false;
	}

	int i = 0;

	for (int loop = 1; loop < source->count; loop++) {
		if (data_compare(&source->items[loop], &source->items[i]) < 0) {
			i = loop;
		}
	}

	data_copy(item, &source->items[i]);

	return true;
}

bool list_equal(const list_dynamic *source, const list_dynamic *target) {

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

bool list_copy(list_dynamic *target, const list_dynamic *source) {

	// your code here

	list_destroy(target);

	if (!list_initialize(target, source->capacity)) {
		return false;
	}

	for (int loop = 0; loop < source->count; loop++) {
		data_copy(&target->items[loop], &source->items[loop]);
	}

	target->count = source->count;

	return true;
}

void list_print(const list_dynamic *source) {
	char string[200];
	printf("capacity: %d\n", source->capacity);
	printf("count: %d\n", source->count);
	printf("  values:\n");
	// Walk through stack from top to bottom using indexes.
	for (int i = 0; i < source->count; i++) {
		data_string(string, sizeof string, &(source->items[i]));
		printf("%s\n", string);
	}
	return;
}
