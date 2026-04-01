/** @file  graph_am.c
 * Adjacency Matrix Graph
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 */
#include "graph_am.h"

//==================================================================================
// Functions

graph_am* graph_am_initialize(int size) {

	// your code here

	graph_am *graph = malloc(sizeof(graph_am));

	if (graph != NULL) {
		graph->size = size;
		graph->values = calloc(size * size, sizeof(int));

		if (graph->values == NULL) {
			free(graph);
			graph = NULL;
		}
	}

	return graph;
}

void graph_am_free(graph_am **source) {

	// your code here

	if (source != NULL && *source != NULL) {
		free((*source)->values);
		free(*source);
		*source = NULL;
	}

}

bool graph_am_add_edge(graph_am *source, const graph_am_edge *edge) {

	// your code here

	bool edge_added = false;

	if (source != NULL && edge != NULL) {
		int row = edge->row;
		int column = edge->col;

		if (row >= 0 && row < source->size && column >= 0
				&& column < source->size) {
			if (row == column) {
				if (*(source->values + row * source->size + column) == 0) {
					*(source->values + row * source->size + column) = 2;
					edge_added = true;
				}
			} else {
				if (*(source->values + row * source->size + column) == 0) {
					*(source->values + row * source->size + column) = 1;
					*(source->values + column * source->size + row) = 1;
					edge_added = true;
				}
			}
		}
	}

	return edge_added;
}

bool graph_am_remove_edge(graph_am *source, const graph_am_edge *edge) {

	// your code here

	bool edge_remove = false;

	if (source != NULL && edge != NULL) {
		int row = edge->row;
		int column = edge->col;

		if (row >= 0 && row < source->size && column >= 0
				&& column < source->size) {

			if (row == column) {
				if (*(source->values + row * source->size + column) == 2) {
					*(source->values + row * source->size + column) = 0;
					*(source->values + column * source->size + row) = 0;
					edge_remove = true;
				}
			} else {
				if (*(source->values + row * source->size + column) == 1) {
					*(source->values + row * source->size + column) = 0;
					*(source->values + column * source->size + row) = 0;
					edge_remove = true;
				}
			}
		}
	}

	return edge_remove;
}

graph_am* graph_am_create(int size, const graph_am_edge *edges, int count) {

	// your code here

	graph_am *graph = graph_am_initialize(size);

	if (graph != NULL && edges != NULL) {
		for (int loop = 0; loop < count; loop++) {
			graph_am_add_edge(graph, &edges[loop]);
		}
	}

	return graph;
}

void graph_am_connected(const graph_am *source, int vertex, int vertices[],
		int *count) {

	// your code here

	*count = 0;

	if (source != NULL && vertex >= 0 && vertex < source->size) {
		for (int loop = 0; loop < source->size; loop++) {
			if (*(source->values + vertex * source->size + loop) != 0) {
				vertices[*count] = loop;
				(*count)++;
			}
		}
	}

}

int graph_am_degree(const graph_am *source, int vertex) {

	// your code here

	int degrees = 0;

	if (source != NULL && vertex >= 0 && vertex < source->size) {
		for (int loop = 0; loop < source->size; loop++) {
			degrees += *(source->values + vertex * source->size + loop);
		}
	}

	return degrees;
}

void graph_am_breadth_traversal(const graph_am *source, int vertex,
		int vertices[], int *count) {

	// your code here

	*count = 0;

	if (source == NULL || vertex < 0 || vertex >= source->size) {
		return;
	}

	int queue[source->size];
	bool visited[source->size];

	for (int loop = 0; loop < source->size; loop++) {
		visited[loop] = false;
	}

	int front = 0;
	int rear = 0;

	queue[rear] = vertex;
	rear++;
	visited[vertex] = true;

	while (front < rear) {
		int curr = queue[front];
		front++;
		vertices[*count] = curr;
		(*count)++;

		for (int loop = 0; loop < source->size; loop++) {
			if (*(source->values + curr * source->size + loop) != 0
					&& !visited[loop]) {
				queue[rear] = loop;
				rear++;
				visited[loop] = true;
			}
		}
	}
}

void graph_am_depth_traversal(const graph_am *source, int vertex,
		int vertices[], int *count) {

	// your code here

	*count = 0;

	if (source == NULL || vertex < 0 || vertex >= source->size) {
		return;
	}

	int stack[source->size];
	bool visited[source->size];

	for (int loop = 0; loop < source->size; loop++) {
		visited[loop] = false;
	}

	int top = -1;
	stack[++top] = vertex;

	while (top >= 0) {
		int curr = stack[top--];

		if (!visited[curr]) {
			visited[curr] = true;
			vertices[*count] = curr;
			(*count)++;

			for (int loop = 0; loop < source->size; loop++) {
				if (*(source->values + curr * source->size + loop) != 0
						&& !visited[loop]) {
					stack[++top] = loop;
				}
			}
		}
	}
}

void graph_am_print(const graph_am *source) {
	// Print the column numbers.
	printf("    ");

	for (int i = 0; i < source->size; i++) {
		printf("%3d", i);
	}
	printf("\n    ");

	for (int i = 0; i < source->size; i++) {
		printf("---");
	}
	printf("\n");

	// Print the row numbers and rows.
	for (int i = 0; i < source->size; i++) {
		printf("%3d|", i);

		for (int j = 0; j < source->size; j++) {
			// find item using offsets
			printf("%3d", *(source->values + i * source->size + j));
		}
		printf("\n");
	}
}
