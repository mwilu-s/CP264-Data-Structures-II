/** @file  main.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "data.h"
#include "avl_linked.h"
#include "pt_linked.h"

#define TST "===========================================\n"
#define SEP "-------------------------------------------\n"

int test_avl_generic(const data_type *values, int count) {
	printf(TST);
	printf("Testing avl_linked\n");
	printf(SEP);

	data_type item;
	char string[400];
	AVL_ERROR error;
	avl_linked *source = avl_initialize();

	printf("source = avl_initialize():\n");

	if (!source) {
		perror("avl could not be initialized");
		return 1;
	}
	printf("avl_print(source)\n");
	avl_print(source);
	printf(SEP);
	printf("avl_empty(source): %s\n", BOOL_STR(avl_empty(source)));
	printf(SEP);

	for (int i = 0; i < count; i++) {
		data_string(string, sizeof string, &values[i]);
		printf("avl_insert(source, %s)\n", string);
		avl_insert(source, &values[i]);
	}
	printf("avl_print(source)\n");
	avl_print(source);
	printf(SEP);
	printf("avl_empty(source): %s\n", BOOL_STR(avl_empty(source)));
	printf(SEP);
	printf("avl_count(source): %d\n", avl_count(source));

	printf(SEP);
	error = avl_valid(source);
	printf("avl_valid(source) -> %s\n", avl_errors[error]);

	printf(SEP);
	printf("Swap root value with left child value\n");
	item = source->root->item;
	source->root->item = source->root->left->item;
	source->root->left->item = item;
	printf("source: ");
	avl_print(source);
	error = avl_valid(source);
	printf("avl_valid(source) -> %s\n", avl_errors[error]);
	printf(SEP);
	// swap values back
	item = source->root->item;
	source->root->item = source->root->left->item;
	source->root->left->item = item;
	printf("Swap root height with left child height\n");
	int temp = source->root->height;
	source->root->height = source->root->left->height;
	source->root->left->height = temp;
	avl_print(source);
	error = avl_valid(source);
	printf("avl_valid(source) -> %s\n", avl_errors[error]);
	printf(SEP);
	// swap heights back
	temp = source->root->height;
	source->root->height = source->root->left->height;
	source->root->left->height = temp;
	printf(SEP);
	printf("avl_destroy(&source)\n");
	avl_destroy(&source);
	printf(SEP);
	printf("Set up and test an unbalanced AVL\n");
	source = avl_initialize();
	source->count = 3;
	// set up root
	item = values[0];
	source->root = malloc(sizeof *source->root);
	source->root->height = 3;
	source->root->right = NULL;
	data_copy(&source->root->item, &item);
	// set up root->left
	item = values[1];
	source->root->left = malloc(sizeof *source->root);
	source->root->left->height = 2;
	source->root->left->right = NULL;
	data_copy(&source->root->left->item, &item);
	// set up root->left->left
	item = values[2];
	source->root->left->left = malloc(sizeof *source->root);
	source->root->left->left->height = 2;
	source->root->left->left->right = NULL;
	data_copy(&source->root->left->left->item, &item);
	source->root->left->left->left = NULL;

	avl_print(source);
	error = avl_valid(source);
	printf("avl_valid(source) -> %s\n", avl_errors[error]);
	printf(SEP);

	// other tests here
	printf("\nother tests here\n");

	printf(SEP);
	printf("avl_destroy(&source)\n");
	avl_destroy(&source);
	return 0;
}

int test_pt_generic(const data_type *values, int count) {
	printf(TST);
	printf("Testing pt_linked\n");
	printf(SEP);

	data_type item;
	data_type key;
	char string[400];
	int len = 0;
	PT_ERROR error;
	pt_linked *source = pt_initialize();

	printf("source = pt_initialize():\n");

	if (!source) {
		perror("pt could not be initialized");
		return 1;
	}
	printf("pt_print(source)\n");
	pt_print(source);
	printf(SEP);
	printf("pt_empty(source): %s\n", BOOL_STR(pt_empty(source)));
	printf(SEP);

	for (int i = 0; i < count; i++) {
		data_string(string, sizeof string, &values[i]);
		printf("pt_insert(source, %s)\n", string);
		pt_insert(source, &values[i]);
	}
	printf("pt_print(source)\n");
	pt_print(source);
	printf(SEP);
	printf("pt_empty(source): %s\n", BOOL_STR(pt_empty(source)));
	printf(SEP);
	printf("pt_count(source): %d\n", pt_count(source));
	printf(SEP);
	// Update count of 2nd value - moves to top
	key = values[1];
	len = snprintf(string, sizeof string, "retrieved = pt_retrieve(source, ");
	len += data_string(string + len, sizeof string - len, &key);
	len += snprintf(string + len, sizeof string - len, ", &item)");
	printf("%s\n", string);
	bool retrieved = pt_retrieve(source, &key, &item);
	printf("retrieved: %s\n", BOOL_STR(retrieved));
	len = snprintf(string, sizeof string, "item: ");
	len += data_string(string + len, sizeof string - len, &item);
	printf("%s\nsource: ", string);
	pt_print(source);
	printf(SEP);
	// update count of last value - moves to top
	len = 0;
	key = values[count - 1];

	for (int i = 0; i < 3; i++) {
		len += snprintf(string + len, sizeof string - len,
				"retrieved = pt_retrieve(source, ");
		len += data_string(string + len, sizeof string - len, &key);
		len += snprintf(string + len, sizeof string - len, ", &item)\n");
		pt_retrieve(source, &key, &item);
	}
	printf("%s\n", string);
	printf("source: ");
	pt_print(source);

	printf(SEP);
	error = pt_valid(source);
	printf("pt_valid(source) -> %s\n", pt_errors[error]);

	printf(SEP);
	printf("Swap root value with left child value\n");
	item = source->root->item;
	source->root->item = source->root->left->item;
	source->root->left->item = item;
	printf("source: ");
	pt_print(source);
	error = pt_valid(source);
	printf("pt_valid(source) -> %s\n", pt_errors[error]);
	printf(SEP);
	// swap values back
	item = source->root->item;
	source->root->item = source->root->left->item;
	source->root->left->item = item;
	printf("Swap root height with left child height\n");
	int temp = source->root->height;
	source->root->height = source->root->left->height;
	source->root->left->height = temp;
	pt_print(source);
	error = pt_valid(source);
	printf("pt_valid(source) -> %s\n", pt_errors[error]);
	printf(SEP);
	// swap heights back
	temp = source->root->height;
	source->root->height = source->root->left->height;
	source->root->left->height = temp;
	printf("Make root node count = 1\n");
	temp = source->root->count;
	source->root->count = 1;
	pt_print(source);
	error = pt_valid(source);
	printf("pt_valid(source) -> %s\n", pt_errors[error]);
	printf(SEP);
	// put count back
	source->root->count = temp;
	// other tests here
	printf("\nother tests here\n");

	printf(SEP);
	printf("pt_destroy(&source)\n");
	pt_destroy(&source);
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

#ifdef USE_INT
    // integer test values
    const data_type values[] = {{2}, {4}, {1}, {7}, {4}, {2}, {9}, {3}, {6}, {6}, {8}};
    int values_count = sizeof values / sizeof *values;
#endif

#ifdef USE_CHAR
	// character test values
	const data_type values[] = { { 'F' }, { 'D' }, { 'A' }, { 'G' }, { 'H' }, {
			'C' }, { 'B' }, { 'E' }, { 'I' } };
	int values_count = sizeof values / sizeof *values;
#endif

#ifdef USE_FOOD
    // food test values
    food_array foods;
    food_array_init(&foods);
    FILE *fp = fopen(FOODS_FILE, "r");
    foods_read(fp, &foods);
    fclose(fp);
    const data_type *values = foods.items;
    int values_count = foods.count;
#endif

//    test_bst_generic(values, values_count);

	test_avl_generic(values, values_count);
	test_pt_generic(values, values_count);

	return 0;
}
