/** @file  main.c
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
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
#include "bst_linked.h"

#define TST "===========================================\n"
#define SEP "-------------------------------------------\n"

int test_bst_generic(const data_type *values, int count) {
	printf(TST);
	printf("Testing bst_linked\n");
	printf(SEP);

	data_type item;
	char string[200];
	bst_linked *source = bst_initialize();

	printf("source = bst_initialize():\n");

	if (!source) {
		perror("bst could not be initialized");
		return 1;
	}
	printf("bst_print(source)\n");
	bst_print(source);
	printf(SEP);
	printf("bst_empty(source): %s\n", BOOL_STR(bst_empty(source)));
	printf(SEP);

	for (int i = 0; i < count; i++) {
		data_string(string, sizeof string, &values[i]);
		printf("bst_insert(source, %s)\n", string);
		bst_insert(source, &values[i]);
	}
	printf("bst_print(source)\n");
	bst_print(source);
	printf(SEP);
	printf("bst_empty(source): %s\n", BOOL_STR(bst_empty(source)));
	printf(SEP);
	printf("bst_count(source): %d\n", bst_count(source));
	printf(SEP);

	// other tests here
	printf("\nother tests here\n\n");

	//bst_retrieve
	data_string(string, sizeof string, &values[3]);
	printf("bst_retrieve(source, %s, &item): %s\n", string,
			BOOL_STR(bst_retrieve(source, &values[3], &item)));
	data_string(string, sizeof string, &item);
	printf("item: %s\n", string);
	printf(SEP);

	//inorder
	data_type *items = malloc(sizeof *items * bst_count(source));
	printf("bst_inorder(source, items)\n");
	bst_inorder(source, items);
	printf("inorder: {");
	for (int i = 0; i < bst_count(source); i++) {
		data_string(string, sizeof string, &items[i]);
		printf("%s", string);
		if (i < bst_count(source) - 1) {
			printf(", ");
		}
	}
	printf("}\n");
	printf(SEP);

	//preorder
	printf("bst_preorder(source, items)\n");
	bst_preorder(source, items);
	printf("preorder: {");
	for (int i = 0; i < bst_count(source); i++) {
		data_string(string, sizeof string, &items[i]);
		printf("%s", string);
		if (i < bst_count(source) - 1) {
			printf(", ");
		}
	}
	printf("}\n");
	printf(SEP);

	//postorder
	printf("bst_postorder(source, items)\n");
	bst_postorder(source, items);
	printf("postorder: {");
	for (int i = 0; i < bst_count(source); i++) {
		data_string(string, sizeof string, &items[i]);
		printf("%s", string);
		if (i < bst_count(source) - 1) {
			printf(", ");
		}
	}
	printf("}\n");
	printf(SEP);

	//min and max
	printf("bst_min(source, &item): %s\n", BOOL_STR(bst_min(source, &item)));
	data_string(string, sizeof string, &item);
	printf("min item: %s\n", string);

	printf("bst_max(source, &item): %s\n", BOOL_STR(bst_max(source, &item)));
	data_string(string, sizeof string, &item);
	printf("max item: %s\n", string);
	printf(SEP);

	//node counting
	printf("bst_leaf_count(source): %d\n", bst_leaf_count(source));
	printf("bst_one_child_count(source): %d\n", bst_one_child_count(source));
	printf("bst_two_child_count(source): %d\n", bst_two_child_count(source));

	int zero = 0, one = 0, two = 0;
	bst_node_counts(source, &zero, &one, &two);
	printf("bst_node_counts(source, &zero, &one, &two)\n");
	printf("zero: %d, one: %d, two: %d\n", zero, one, two);
	printf(SEP);

	// balanced and valid
	printf("bst_balanced(source): %s\n", BOOL_STR(bst_balanced(source)));
	printf("bst_valid(source): %s\n", BOOL_STR(bst_valid(source)));
	printf(SEP);

	//copy and equal
	bst_linked *copy = NULL;
	printf("bst_copy(&copy, source): %s\n", BOOL_STR(bst_copy(&copy, source)));
	printf("bst_print(copy)\n");
	bst_print(copy);
	printf("bst_equal(copy, source): %s\n", BOOL_STR(bst_equal(copy, source)));
	printf(SEP);

	//remove leaf
	data_string(string, sizeof string, &values[4]);
	printf("bst_remove(source, %s, &item): %s\n", string,
			BOOL_STR(bst_remove(source, &values[4], &item)));
	data_string(string, sizeof string, &item);
	printf("removed item: %s\n", string);
	printf("bst_print(source)\n");
	bst_print(source);
	printf("bst_count(source): %d\n", bst_count(source));
	printf("bst_valid(source): %s\n", BOOL_STR(bst_valid(source)));
	printf(SEP);

	//removing node with one/two children
	data_string(string, sizeof string, &values[1]);
	printf("bst_remove(source, %s, &item): %s\n", string,
			BOOL_STR(bst_remove(source, &values[1], &item)));
	data_string(string, sizeof string, &item);
	printf("removed item: %s\n", string);
	printf("bst_print(source)\n");
	bst_print(source);
	printf("bst_count(source): %d\n", bst_count(source));
	printf("bst_valid(source): %s\n", BOOL_STR(bst_valid(source)));
	printf(SEP);

	//compare source and target
	printf("bst_equal(copy, source): %s\n", BOOL_STR(bst_equal(copy, source)));
	printf(SEP);

	printf(SEP);
	printf("bst_destroy(&source)\n");
	bst_destroy(&source);
	return 0;
}

/**
 * Change commenting in data.h in order to use a given data type.
 *
 * @param argc - unused
 * @param argv - unused
 * @return
 */
int main(int argc, char *argv[]) {
	setbuf(stdout, NULL);

#ifdef USE_INT
	// integer test values
	const data_type values[] = { { 11 }, { 7 }, { 6 }, { 9 }, { 8 }, { 15 }, {
			12 }, { 18 } };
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

	test_bst_generic(values, values_count);
	return 0;
}
