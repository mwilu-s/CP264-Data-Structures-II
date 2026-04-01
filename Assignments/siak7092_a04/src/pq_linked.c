/** @file  pq_linked.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-03-13
 *
 * -------------------------------------
 */
//==================================================================================
// Includes
#include "pq_linked.h"

//==================================================================================
// Functions

pq_linked* pq_initialize() {

	// your code here

	pq_linked *source = malloc(sizeof *source);

	if (source != NULL) {
		source->front = NULL;
		source->rear = NULL;
		source->count = 0;
	}

	return source;
}

void pq_destroy(pq_linked **source) {

	// your code here

	if (source != NULL && *source != NULL) {
		pq_node *node = (*source)->front;

		while (node != NULL) {
			pq_node *temp_node = node;
			node = node->next;
			free(temp_node);
		}

		free(*source);
		*source = NULL;
	}
}

bool pq_empty(const pq_linked *source) {

	// your code here

	return source->count == 0;
}

int pq_count(const pq_linked *source) {

	// your code here

	return source->count;
}

bool pq_insert(pq_linked *source, const data_type *item) {

	// your code here
	pq_node *node = malloc(sizeof *node);

	if (node == NULL) {
		return false;
	}

	data_copy(&node->item, item);
	node->next = NULL;

	if (source->front == NULL) {
		source->front = node;
		source->rear = node;
	} else if (data_compare(item, &source->front->item) > 0) {
		node->next = source->front;
		source->front = node;
	} else {
		pq_node *prev_node = source->front;
		pq_node *curr = source->front->next;

		while (curr != NULL && data_compare(item, &curr->item) <= 0) {
			prev_node = curr;
			curr = curr->next;
		}

		node->next = curr;
		prev_node->next = node;

		if (curr == NULL) {
			source->rear = node;
		}
	}

	source->count++;

	return true;
}

bool pq_peek(const pq_linked *source, data_type *item) {

	// your code here
	if (pq_empty(source)) {
		return false;
	}

	data_copy(item, &source->front->item);

	return true;
}

bool pq_remove(pq_linked *source, data_type *item) {

	// your code here

	if (pq_empty(source)) {
		return false;
	}

	pq_node *temp_node = source->front;
	data_copy(item, &temp_node->item);
	source->front = temp_node->next;

	if (source->front == NULL) {
		source->rear = NULL;
	}

	free(temp_node);
	source->count--;

	return true;
}

bool pq_equal(const pq_linked *source, const pq_linked *target) {

	// your code here
	if (source->count != target->count) {
		return false;
	}

	pq_node *s_node = source->front;
	pq_node *t_node = target->front;

	while (s_node != NULL && t_node != NULL) {
		if (data_compare(&s_node->item, &t_node->item) != 0) {
			return false;
		}

		s_node = s_node->next;
		t_node = t_node->next;
	}

	return true;
}

bool pq_copy(pq_linked **target, const pq_linked *source) {

	// your code here

	if (*target != NULL) {
		pq_destroy(target);
	}

	*target = pq_initialize();

	if (*target == NULL) {
		return false;
	}

	pq_node *node = source->front;

	while (node != NULL) {
		if (!pq_insert(*target, &node->item)) {
			pq_destroy(target);
			return false;
		}
		node = node->next;
	}

	return true;
}

void pq_print(const pq_linked *source) {
	char string[200];
	pq_node *curr = source->front;

	while (curr != NULL) {
		data_string(string, sizeof string, &curr->item);
		printf("%s\n", string);
		curr = curr->next;
	}
	return;
}
