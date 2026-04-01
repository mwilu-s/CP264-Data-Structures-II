/** @file  name_set.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-02-12
 *
 * -------------------------------------
 */
#include "name_set.h"

// ==============================================================================================
// Functions

name_set* name_set_initialize() {

	// your code here

	name_set *set = malloc(sizeof(name_set));

	if (set != NULL) {
		set->front = NULL;
		set->rear = NULL;
		set->count = 0;
	}

	return set;
}

int name_set_free(name_set **source) {

	// your code here

	int free_nodes = 0;

	if (source != NULL && *source != NULL) {
		name_node *node1 = (*source)->front;
		name_node *node2 = NULL;

		while (node1 != NULL) {
			node2 = node1;
			node1 = node1->next;
			free(node2);
			free_nodes++;
		}

		free(*source);
		*source = NULL;
		free_nodes++;
	}

	return free_nodes;
}

bool name_set_append(name_set *source, const char *first_name,
		const char *last_name) {

	// your code here

	bool flag_check = true;
	name_node *node1 = malloc(sizeof(name_node));

	if (source == NULL || first_name == NULL || last_name == NULL) {
		flag_check = false;
		return flag_check;
	}

	if (name_set_contains(source, first_name, last_name)) {
		flag_check = false;
		return flag_check;
	}

	if (node1 == NULL) {
		flag_check = false;
		return flag_check;
	}

	strncpy(node1->first_name, first_name, NAME_LEN - 1);
	node1->first_name[NAME_LEN - 1] = '\0';

	strncpy(node1->last_name, last_name, NAME_LEN - 1);
	node1->last_name[NAME_LEN - 1] = '\0';

	node1->next = NULL;

	if (source->front == NULL) {
		source->front = node1;
		source->rear = node1;
	} else {
		source->rear->next = node1;
		source->rear = node1;
	}

	source->count++;

	return flag_check;
}

bool name_set_contains(const name_set *source, const char *first_name,
		const char *last_name) {

	// your code here

	bool flag_check = false;

	if (source == NULL) {
		return flag_check;
	}

	name_node *node1 = source->front;

	while (node1 != NULL) {
		if (strcmp(node1->first_name, first_name) == 0
				&& strcmp(node1->last_name, last_name) == 0) {
			flag_check = true;
			break;
		}

		node1 = node1->next;
	}

	return flag_check;
}

int name_set_count(const name_set *source) {

	// your code here
	if (source == NULL) {
		return 0;
	}

	return source->count;
}

void name_set_print(const name_set *source) {
	// Set node to point to the first node in the set.
	name_node *node = source->front;

	// Traverse the set.
	while (node != NULL) {
		printf("%s, %s\n", node->last_name, node->first_name);
		// Update the pointer to the next node.
		node = node->next;
	}
	return;
}
