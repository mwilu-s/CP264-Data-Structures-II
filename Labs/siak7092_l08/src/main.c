/** @file  main.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-03-13
 *
 * -------------------------------------
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "min_heap.h"

#define TST "===========================================\n"
#define SEP "-------------------------------------------\n"
#define BOOL_STR(x) ((x)?"true":"false")  // converts bool type to string

int test_heap(void) {
	// integer test values
	const int values[] = { 11, 7, 15, 6, 9, 12, 18, 8 };
	int count = sizeof values / sizeof *values;
	int array[count]; // second array for sorting
	int value;
	printf(TST);
	printf("array[]: {");

	for (int i = 0; i < count; i++) {
		printf("%d, ", values[i]);
	}
	printf("}\n");
	printf(SEP);
	printf("Testing min_heap\n");
	printf(SEP);
	printf("min_heap *source = min_heap_initialize(%d)\n", count);
	min_heap *source = min_heap_initialize(count);

	if (!source) {
		perror("heap could not be initialized");
		return 1;
	}
	printf(SEP);
	printf("min_heap_print(source)\n");
	min_heap_print(source);
	printf("min_heap_empty(source): %s\n", BOOL_STR(min_heap_empty(source)));
	printf("min_heap_full(source): %s\n", BOOL_STR(min_heap_full(source)));
	printf("min_heap_valid(source): %s\n", BOOL_STR(min_heap_valid(source)));
	printf(SEP);

	for (int i = 0; i < count; i++) {
		printf("inserted = min_heap_insert(source, %d)\n", values[i]);
		min_heap_insert(source, values[i]);
	}
	printf("min_heap_print(source)\n");
	min_heap_print(source);
	printf(SEP);
	printf("min_heap_empty(source): %s\n", BOOL_STR(min_heap_empty(source)));
	printf("min_heap_full(source): %s\n", BOOL_STR(min_heap_full(source)));
	printf("min_heap_valid(source): %s\n", BOOL_STR(min_heap_valid(source)));
	printf(SEP);
	// Remove all data from the heap and copy to an array.
	printf("Remove all data from heap:\n");

	while (!min_heap_empty(source)) {
		min_heap_remove(source, &value);
		printf("removed = min_heap_remove(source, &value) -> value: %d\n",
				value);
	}
	printf(SEP);
	printf("min_heap_heapify(source, values, %d)\n", count);
	min_heap_heapify(source, values, count);
	printf("min_heap_print(source)\n");
	min_heap_print(source);
	printf(SEP);
	int key = 13;
	printf("replaced = min_heap_replace(source, %d, &value)\n", key);
	min_heap_replace(source, key, &value);
	printf("value: %d\n", value);
	printf("min_heap_print(source)\n");
	min_heap_print(source);
	printf(SEP);
	printf("min_heap_valid(source): %s\n", BOOL_STR(min_heap_valid(source)));
	printf(SEP);

	for (int i = 0; i < count; i++) {
		array[i] = values[i];
	}
	printf("min_heap_sort(array, %d)\n", count);
	min_heap_sort(array, count);
	printf("after sorting: {");

	for (int i = 0; i < count; i++) {
		printf("%d, ", array[i]);
	}
	printf("}\n");
	printf(SEP);
	printf("min_heap_free(&source)\n");
	min_heap_free(&source);
	printf("source: %p\n", source);
	return 0;
}

/**
 * Change commenting here and in data.h in order to use a given data type.
 *
 * @param argc - unused
 * @param argv - unused
 * @return
 */
int main(int argc, char *argv[]) {
	setbuf(stdout, NULL);

	test_heap();
	return 0;
}
