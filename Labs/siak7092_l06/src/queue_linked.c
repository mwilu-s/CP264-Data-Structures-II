/** @file  queue_linked.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-02-27
 *
 * -------------------------------------
 */
//==================================================================================
// Includes
#include "queue_linked.h"

//==================================================================================
// Local Helper Functions

// your code here, if any

//==================================================================================
// Functions

queue_linked* queue_initialize() {

	// your code here

	queue_linked *q = malloc(sizeof(queue_linked));

	if (q != NULL) {
		q->front = NULL;
		q->rear = NULL;
		q->count = 0;
	}

	return q;
}

void queue_destroy(queue_linked **source) {

	// your code here

	if (source != NULL && *source != NULL) {
		queue_node *q_node = (*source)->front;

		while (q_node != NULL) {
			queue_node *q_node2 = q_node;
			q_node = q_node->next;
			free(q_node2);

		}

		free(*source);
		*source = NULL;
	}
}

bool queue_empty(const queue_linked *source) {

	// your code here

	return source->count == 0;
}

int queue_count(const queue_linked *source) {

	// your code here

	return source->count;
}

bool queue_insert(queue_linked *source, const data_type *item) {

	// your code here

	if (source == NULL || item == NULL) {
		return false;
	}

	queue_node *q_node = malloc(sizeof(queue_node));

	if (q_node == NULL) {
		return false;
	}

	if (source->rear == NULL) {
		source->front = q_node;
		source->rear = q_node;
	} else {
		source->rear->next = q_node;
		source->rear = q_node;
	}

	source->count++;

	return true;
}

bool queue_peek(const queue_linked *source, data_type *item) {

	// your code here

	if (queue_empty(source) || item == NULL) {
		return false;
	}

	data_copy(item, &source->front->item);

	return true;
}

bool queue_remove(queue_linked *source, data_type *item) {

	// your code here

	if (queue_empty(source) || item == NULL) {
		return false;
	}

	queue_node *q_node = source->front;
	data_copy(item, &q_node->item);
	source->front = q_node->next;

	if (source->front == NULL) {
		source->rear = NULL;
	}

	free(q_node);
	source->count--;

	return true;
}

bool queue_equal(const queue_linked *source, const queue_linked *target) {

	// your code here

	if (source->count != target->count) {
		return false;
	}

	queue_node *s_node = source->front;
	queue_node *t_node = target->front;

	while (s_node != NULL) {
		if (data_compare(&s_node->item, &t_node->item) != 0) {
			return false;
		}

		s_node = s_node->next;
		t_node = t_node->next;
	}

	return true;
}

bool queue_copy(queue_linked **target, const queue_linked *source) {

	// your code here

	if (source == NULL) {
		return false;
	}

	if (*target != NULL) {
		queue_destroy(target);
	}

	*target = queue_initialize();

	if (*target == NULL) {
		return false;
	}

	queue_node *q_node = source->front;

	while (q_node != NULL) {
		if (!queue_insert(*target, &q_node->item)) {
			return false;
		}

		q_node = q_node->next;
	}

	return true;
}

void queue_append(queue_linked *target, queue_linked *source) {

	// your code here

	if (queue_empty(source)) {
		return;
	}

	if (queue_empty(target)) {
		target->front = source->front;
		target->rear = source->rear;

	} else {
		target->rear->next = source->front;
		target->rear = source->rear;

	}

	target->count += source->count;

	source->front = NULL;
	source->rear = NULL;
	source->count = 0;

}

void queue_combine(queue_linked *target, queue_linked *source1,
		queue_linked *source2) {

	// your code here

	while (!queue_empty(source1) || !queue_empty(source2)) {
		if (!queue_empty(source1)) {
			queue_node *q_node = source1->front;
			source1->front = q_node->next;

			if (source1->front == NULL) {
				source1->rear = NULL;
			}

			source1->count--;
			q_node->next = NULL;

			if (queue_empty(target)) {
				target->front = target->rear = q_node;

			} else {
				target->rear->next = q_node;
				target->rear = q_node;
			}

			target->count++;
		}

		if (!queue_empty(source2)) {
			queue_node *q_node = source2->front;
			source2->front = q_node->next;

			if (source2->front == NULL) {
				source2->rear = NULL;
			}

			source2->count--;
			q_node->next = NULL;

			if (queue_empty(target)) {
				target->front = target->rear = q_node;

			} else {
				target->rear->next = q_node;
				target->rear = q_node;
			}

			target->count++;
		}

	}

}

void queue_split_alt(queue_linked *target1, queue_linked *target2,
		queue_linked *source) {

	// your code here

	bool qsa = true;

	while (!queue_empty(source)) {
		queue_node *q_node = source->front;
		source->front = q_node->next;

		if (source->front == NULL) {
			source->rear = NULL;
		}

		source->count--;
		q_node->next = NULL;
		queue_linked *t_linked = qsa ? target1 : target2;

		if (queue_empty(t_linked)) {
			t_linked->front = t_linked->rear = q_node;

		} else {
			t_linked->rear->next = q_node;
			t_linked->rear = q_node;

		}

		t_linked->count++;
		qsa = !(qsa);
	}
}

void queue_print(const queue_linked *source) {
	char string[200];
	queue_node *current = source->front;

	while (current != NULL) {
		data_string(string, sizeof string, &current->item);
		printf("%s\n", string);
		current = current->next;
	}
	return;
}
