/** @file  pt_linked.c
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 */
#include "pt_linked.h"

// Macro for comparing node heights
#define MAX_HEIGHT(a,b) ((a) > (b) ? a : b)

/**
 * String values of pt_errors enums
 */
const char *const pt_errors[] = { "PT_VALID", "PT_BAD_CHILDREN",
		"PT_HEIGHT_VIOLATION", "PT_BAD_COUNTS" };

//==================================================================================
// Local Helper Functions

/**
 * Initializes a new node with a copy of item.
 *
 * @param item - pointer to the item to assign to the node
 * @return - pointer to a node
 */
static pt_node* pt_node_initialize(const data_type *item) {
	// Base case: add a new node containing a copy of item.
	pt_node *node = malloc(sizeof *node);

	if (node != NULL) {
		data_copy(&node->item, item);
		node->height = 1;
		node->count = 1;
		node->left = NULL;
		node->right = NULL;
	}
	// returns NULL if malloc fails
	return node;
}

/**
 * Helper function to determine the height of node - handles empty node.
 *
 * @param node - pointer to a node
 * @return - height of the current node
 */
static inline int pt_node_height(const pt_node *node) {
	return node ? node->height : 0;
}

static void pt_update_height(pt_node *node) {

	if (node != NULL) {
		node->height = 1
				+ MAX_HEIGHT(pt_node_height(node->left),
						pt_node_height(node->right));
	}

}

static pt_node* pt_rotate_left(pt_node *root) {

	pt_node *new_root = root->right;
	pt_node *root2 = new_root->left;

	new_root->left = root;
	root->right = root2;

	pt_update_height(root);
	pt_update_height(new_root);

	return new_root;
}

static pt_node* pt_rotate_right(pt_node *root) {

	pt_node *new_root = root->left;
	pt_node *root2 = new_root->right;

	new_root->right = root;
	root->left = root2;

	pt_update_height(root);
	pt_update_height(new_root);

	return new_root;
}

static pt_node* pt_rebalance_counts(pt_node *node) {

	if (node != NULL) {
		int lCount = node->left ? node->left->count : -1;
		int rCount = node->right ? node->right->count : -1;

		if (lCount > node->count && lCount >= rCount) {
			node = pt_rotate_right(node);
		} else if (rCount > node->count) {
			node = pt_rotate_left(node);
		} else {
			pt_update_height(node);
		}
	}

	return node;
}

static void pt_destroy_aux(pt_node **node) {

	if (node != NULL && *node != NULL) {
		pt_destroy_aux(&(*node)->left);
		pt_destroy_aux(&(*node)->right);
		free(*node);
		*node = NULL;
	}
}

static void pt_preorder_aux(const pt_node *node, data_type *items, int *index) {

	if (node != NULL) {
		data_copy(&items[*index], &node->item);
		(*index)++;
		pt_preorder_aux(node->left, items, index);
		pt_preorder_aux(node->right, items, index);
	}
}

static pt_node* pt_insert_aux(pt_node *node, const data_type *item,
bool *inserted) {

	if (node == NULL) {
		node = pt_node_initialize(item);
		if (node != NULL) {
			*inserted = true;
		}

		return node;
	}

	int comparison = data_compare(item, &node->item);

	if (comparison < 0) {
		node->left = pt_insert_aux(node->left, item, inserted);
	} else if (comparison > 0) {
		node->right = pt_insert_aux(node->right, item, inserted);
	} else {
		node->count++;
	}

	pt_update_height(node);
	node = pt_rebalance_counts(node);

	return node;
}

static pt_node* pt_retrieve_aux(pt_node *node, const data_type *key,
		data_type *item, bool *found) {

	if (node == NULL) {
		return NULL;
	}

	int comparison = data_compare(key, &node->item);

	if (comparison < 0) {
		node->left = pt_retrieve_aux(node->left, key, item, found);
	} else if (comparison > 0) {
		node->right = pt_retrieve_aux(node->right, key, item, found);
	} else {
		data_copy(item, &node->item);
		node->count++;
		*found = true;
	}

	if (node != NULL) {
		pt_update_height(node);
		node = pt_rebalance_counts(node);
	}

	return node;
}

static PT_ERROR pt_valid_aux(const pt_node *node, int *height) {

	PT_ERROR result = PT_VALID;

	if (node == NULL) {
		*height = 0;
		return PT_VALID;
	}

	int lHeight = 0;
	int rHeight = 0;

	if (node->left != NULL
			&& data_compare(&node->left->item, &node->item) >= 0) {
		return PT_BAD_CHILDREN;
	}
	if (node->right != NULL
			&& data_compare(&node->right->item, &node->item) <= 0) {
		return PT_BAD_CHILDREN;
	}
	if (node->left != NULL && node->left->count > node->count) {
		return PT_BAD_COUNTS;
	}
	if (node->right != NULL && node->right->count > node->count) {
		return PT_BAD_COUNTS;
	}

	result = pt_valid_aux(node->left, &lHeight);
	if (result != PT_VALID) {
		return result;
	}

	result = pt_valid_aux(node->right, &rHeight);
	if (result != PT_VALID) {
		return result;
	}

	*height = 1 + MAX_HEIGHT(lHeight, rHeight);
	if (node->height != *height) {
		return PT_HEIGHT_VIOLATION;
	}

	return PT_VALID;
}

//==================================================================================
// Functions

pt_linked* pt_initialize() {
	// Allocate memory to the list header
	pt_linked *source = malloc(sizeof *source);

	if (source) {
		// Initialize the list structure
		source->root = NULL;
		source->count = 0;
	}
	// returns NULL if malloc fails
	return source;
}

void pt_destroy(pt_linked **source) {

	// your code here

	if (source != NULL && *source != NULL) {
		pt_destroy_aux(&(*source)->root);
		free(*source);
		*source = NULL;
	}
}

bool pt_empty(const pt_linked *source) {

	// your code here

	return source == NULL || source->count == 0;
}

int pt_count(const pt_linked *source) {

	// your code here

	return source ? source->count : 0;
}

bool pt_insert(pt_linked *source, const data_type *item) {

	// your code here

	bool pt_inserted = false;

	if (source != NULL && item != NULL) {
		source->root = pt_insert_aux(source->root, item, &pt_inserted);

		if (pt_inserted) {
			source->count++;
		}
	}

	return pt_inserted;
}

bool pt_retrieve(pt_linked *source, const data_type *key, data_type *item) {

	// your code here

	bool pt_found = false;

	if (source != NULL && key != NULL && item != NULL) {
		source->root = pt_retrieve_aux(source->root, key, item, &pt_found);
	}

	return pt_found;

}

void pt_preorder(const pt_linked *source, data_type *items) {

	// your code here

	int index = 0;

	if (source != NULL && items != NULL) {
		pt_preorder_aux(source->root, items, &index);

	}
}

PT_ERROR pt_valid(const pt_linked *source) {

	// your code here

	int height = 0;

	if (source == NULL) {
		return PT_VALID;

	}

	return pt_valid_aux(source->root, &height);
}

/**
 * Private helper function to print contents of BS in preorder.
 *
 * @param to_string - function to print data_type
 * @param node - pointer to pt_node
 */
static void pt_print_aux(pt_node *node) {
	char string[200];

	if (node != NULL) {
		data_string(string, sizeof string, &node->item);
		printf("%s(%d)\n", string, node->count);
		pt_print_aux(node->left);
		pt_print_aux(node->right);
	}
	return;
}

int pt_error_string(char *string, size_t size, PT_ERROR error) {
	return snprintf(string, size, pt_errors[error]);
}

// Prints the items in a BST in preorder.
void pt_print(const pt_linked *source) {
	printf("  count: %d, height: %d, items:\n", source->count,
			source->root ? source->root->height : 0);
	pt_print_aux(source->root);
	printf("\n");
	return;
}

