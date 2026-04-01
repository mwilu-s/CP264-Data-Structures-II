/** @file  list_linked.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-03-13
 *
 * -------------------------------------
 */
#include "list_linked.h"

//==================================================================================
// Private Helper Functions

// add static helper functions here

static list_node* list_node_create_helper(const data_type *item) {
	list_node *node = malloc(sizeof *node);

	if (node != NULL) {
		data_copy(&node->item, item);
		node->next = NULL;
	}

	return node;
}

static void list_move_front_to_rear(list_linked *target, list_linked *source) {
	if (source->front != NULL) {
		list_node *node = source->front;
		source->front = source->front->next;

		if (source->front == NULL) {
			source->rear = NULL;
		}
		source->count--;
		node->next = NULL;

		if (target->rear == NULL) {
			target->front = node;
			target->rear = node;
		} else {
			target->rear->next = node;
			target->rear = node;
		}

		target->count++;
	}
}
//==================================================================================
// Functions

list_linked* list_initialize() {

	// your code here

	list_linked *source = malloc(sizeof *source);

	if (source != NULL) {
		source->front = NULL;
		source->rear = NULL;
		source->count = 0;
	}

	return source;
}

void list_destroy(list_linked **source) {

	// your code here

	if (source != NULL && *source != NULL) {
		list_node *node = (*source)->front;

		while (node != NULL) {
			list_node *temp_node = node;
			node = node->next;
			free(temp_node);
		}

		free(*source);
		*source = NULL;
	}
}

bool list_empty(const list_linked *source) {

	// your code here

	return source->count == 0;
}

int list_count(const list_linked *source) {

	// your code here

	return source->count;
}

bool list_append(list_linked *source, const data_type *item) {

	// your code here
	list_node *node = list_node_create_helper(item);

	if (node == NULL) {
		return false;
	}

	if (source->rear == NULL) {
		source->front = node;
		source->rear = node;
	} else {
		source->rear->next = node;
		source->rear = node;
	}

	source->count++;

	return true;
}

bool list_prepend(list_linked *source, data_type *item) {

	// your code here

	list_node *node = list_node_create_helper(item);

	if (node == NULL) {
		return false;
	}

	node->next = source->front;
	source->front = node;

	if (source->rear == NULL) {
		source->rear = node;
	}

	source->count++;

	return true;
}

bool list_insert(list_linked *source, int i, data_type *item) {

	// your code here

	if (i <= 0) {
		return list_prepend(source, item);

	} else if (i >= source->count) {
		return list_append(source, item);

	} else {
		list_node *node = list_node_create_helper(item);

		if (node == NULL) {
			return false;
		}

		list_node *prev_node = source->front;

		for (int loop = 0; loop < i - 1; loop++) {
			prev_node = prev_node->next;
		}

		node->next = prev_node->next;
		prev_node->next = node;
		source->count++;

		return true;
	}

}

bool list_peek(const list_linked *source, data_type *item) {

	// your code here

	if (list_empty(source)) {
		return false;
	}

	data_copy(item, &source->front->item);

	return true;
}

bool list_key_find(const list_linked *source, const data_type *key,
		data_type *item) {

	// your code here

	list_node *node = source->front;

	while (node != NULL) {
		if (data_compare(&node->item, key) == 0) {
			data_copy(item, &node->item);
			return true;
		}

		node = node->next;
	}

	return false;
}

bool list_key_remove(list_linked *source, const data_type *key, data_type *item) {

	// your code here

	if (list_empty(source)) {
		return false;
	}

	list_node *node = source->front;
	list_node *prev_node = NULL;

	while (node != NULL) {
		if (data_compare(&node->item, key) == 0) {
			data_copy(item, &node->item);

			if (prev_node == NULL) {
				source->front = node->next;

			} else {
				prev_node->next = node->next;
			}

			if (node == source->rear) {
				source->rear = prev_node;
			}

			free(node);
			source->count--;

			return true;
		}

		prev_node = node;
		node = node->next;
	}

	return false;
}

bool list_remove_front(list_linked *source, data_type *item) {

	// your code here
	if (list_empty(source)) {
		return false;
	}

	list_node *temp_node = source->front;
	data_copy(item, &temp_node->item);
	source->front = temp_node->next;

	if (source->front == NULL) {
		source->rear = NULL;
	}

	free(temp_node);
	source->count--;

	return true;
}

int list_key_index(const list_linked *source, const data_type *key) {

	// your code here
	list_node *node = source->front;
	int i = 0;

	while (node != NULL) {
		if (data_compare(&node->item, key) == 0) {
			return i;
		}
		node = node->next;
		i++;
	}

	return -1;
}

bool list_key_contains(const list_linked *source, const data_type *key) {

	// your code here

	return list_key_index(source, key) != -1;
}

int list_key_count(const list_linked *source, const data_type *key) {

	// your code here

	list_node *node = source->front;
	int count = 0;

	while (node != NULL) {
		if (data_compare(&node->item, key) == 0) {
			count++;
		}
		node = node->next;
	}

	return count;
}

bool list_index_remove(list_linked *source, int i, data_type *item) {

	// your code here

	if (list_empty(source) || i < 0 || i >= source->count) {
		return false;
	}

	if (i == 0) {
		return list_remove_front(source, item);
	}

	list_node *prev_node = source->front;

	for (int loop = 0; loop < i - 1; loop++) {
		prev_node = prev_node->next;
	}

	list_node *node = prev_node->next;
	data_copy(item, &node->item);
	prev_node->next = node->next;

	if (node == source->rear) {
		source->rear = prev_node;
	}

	free(node);
	source->count--;

	return true;
}

bool list_max(const list_linked *source, data_type *item) {

	// your code here
	if (list_empty(source)) {
		return false;
	}

	list_node *node = source->front;
	data_copy(item, &node->item);
	node = node->next;

	while (node != NULL) {
		if (data_compare(&node->item, item) > 0) {
			data_copy(item, &node->item);
		}

		node = node->next;
	}

	return true;
}

bool list_min(const list_linked *source, data_type *item) {

	// your code here
	if (list_empty(source)) {
		return false;
	}

	list_node *node = source->front;
	data_copy(item, &node->item);
	node = node->next;

	while (node != NULL) {
		if (data_compare(&node->item, item) < 0) {
			data_copy(item, &node->item);
		}

		node = node->next;
	}

	return true;
}

void list_clean(list_linked *source) {

	// your code here

	list_node *node = source->front;

	while (node != NULL) {
		list_node *prev_node = node;
		list_node *node2 = node->next;

		while (node2 != NULL) {
			if (data_compare(&node->item, &node2->item) == 0) {
				prev_node->next = node2->next;

				if (node2 == source->rear) {
					source->rear = prev_node;
				}

				free(node2);
				node2 = prev_node->next;
				source->count--;
			} else {
				prev_node = node2;
				node2 = node2->next;
			}
		}

		node = node->next;
	}
}

bool list_equal(const list_linked *target, const list_linked *source) {

	// your code here
	if (target->count != source->count) {
		return false;
	}

	list_node *node1 = target->front;
	list_node *node2 = source->front;

	while (node1 != NULL && node2 != NULL) {
		if (data_compare(&node1->item, &node2->item) != 0) {
			return false;
		}

		node1 = node1->next;
		node2 = node2->next;
	}

	return true;
}

void list_combine(list_linked *target, list_linked *source1,
		list_linked *source2) {

	// your code here

	while (source1->front != NULL || source2->front != NULL) {
		if (source1->front != NULL) {
			list_move_front_to_rear(target, source1);
		}
		if (source2->front != NULL) {
			list_move_front_to_rear(target, source2);
		}
	}
}

void list_split_alt(list_linked *target1, list_linked *target2,
		list_linked *source) {

	// your code here

	bool split = true;

	while (source->front != NULL) {
		if (split) {
			list_move_front_to_rear(target1, source);
		} else {
			list_move_front_to_rear(target2, source);
		}
		split = !split;
	}
}

void list_split(list_linked *target1, list_linked *target2, list_linked *source) {

	// your code here

	int split = (source->count + 1) / 2;

	for (int loop = 0; loop < split; loop++) {
		list_move_front_to_rear(target1, source);
	}

	while (source->front != NULL) {
		list_move_front_to_rear(target2, source);
	}

}

void list_split_key(list_linked *target1, list_linked *target2,
		list_linked *source, data_type *key) {

	// your code here

	while (source->front != NULL) {
		if (data_compare(&source->front->item, key) < 0) {
			list_move_front_to_rear(target1, source);
		} else {
			list_move_front_to_rear(target2, source);
		}
	}

}

bool list_copy(list_linked **target, const list_linked *source) {

	// your code here

	if (*target != NULL) {
		list_destroy(target);
	}

	*target = list_initialize();

	if (*target == NULL) {
		return false;
	}

	list_node *node = source->front;

	while (node != NULL) {
		if (!list_append(*target, &node->item)) {
			list_destroy(target);
			return false;
		}
		node = node->next;
	}

	return true;
}

// Prints the items in a list from front to rear.
void list_print(const list_linked *source) {
	char string[200];
	list_node *current = source->front;

	while (current != NULL) {
		data_string(string, sizeof string, &current->item);
		printf("%s\n", string);
		current = current->next;
	}
	return;
}
