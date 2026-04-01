/** @file  avl_linked.c
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 */
#include "avl_linked.h"

// Macro for comparing node heights
#define MAX_HEIGHT(a,b) ((a) > (b) ? a : b)

/**
 * String values of avl_errors enums
 */
const char *const avl_errors[] = { "AVL_VALID", "AVL_BAD_CHILDREN",
		"AVL_HEIGHT_VIOLATION", "AVL_NOT_BALANCED" };

//==================================================================================
// Local Helper Functions

/**
 * Initializes a new node with a copy of item.
 *
 * @param item - pointer to the item to assign to the node
 * @return - pointer to a node
 */
static avl_node* avl_node_initialize(const data_type *item) {
	// Base case: add a new node containing a copy of item
	avl_node *node = malloc(sizeof *node);

	if (node != NULL) {
		data_copy(&node->item, item);
		node->height = 1;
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
static inline int avl_node_height(const avl_node *node) {
	return node ? node->height : 0;
}

static void avl_update_height(avl_node *node) {

	if (node != NULL) {
		node->height = 1
				+ MAX_HEIGHT(avl_node_height(node->left),
						avl_node_height(node->right));
	}
}

static int avl_balance_factor(const avl_node *node) {

	return node ? avl_node_height(node->left) - avl_node_height(node->right) : 0;
}

static avl_node* avl_rotate_left(avl_node *root) {

	avl_node *new_root = root->right;
	avl_node *root2 = new_root->left;

	new_root->left = root;
	root->right = root2;

	avl_update_height(root);
	avl_update_height(new_root);

	return new_root;
}

static avl_node* avl_rotate_right(avl_node *root) {
	avl_node *new_root = root->left;
	avl_node *root2 = new_root->right;

	new_root->right = root;
	root->left = root2;

	avl_update_height(root);
	avl_update_height(new_root);

	return new_root;
}

static avl_node* avl_rebalance(avl_node *node) {

	if (node != NULL) {
		int node_balance = avl_balance_factor(node);

		if (node_balance > 1) {

			if (avl_balance_factor(node->left) < 0) {
				node->left = avl_rotate_left(node->left);
			}

			node = avl_rotate_right(node);

		} else if (node_balance < -1) {

			if (avl_balance_factor(node->right) > 0) {
				node->right = avl_rotate_right(node->right);
			}

			node = avl_rotate_left(node);
		}
	}

	return node;
}

static void avl_destroy_aux(avl_node **node) {

	if (node != NULL && *node != NULL) {
		avl_destroy_aux(&(*node)->left);
		avl_destroy_aux(&(*node)->right);
		free(*node);
		*node = NULL;
	}
}

static void avl_inorder_aux(const avl_node *node, data_type *items, int *index) {

	if (node != NULL) {
		avl_inorder_aux(node->left, items, index);
		data_copy(&items[*index], &node->item);
		(*index)++;
		avl_inorder_aux(node->right, items, index);
	}
}

static void avl_preorder_aux(const avl_node *node, data_type *items, int *index) {

	if (node != NULL) {
		data_copy(&items[*index], &node->item);
		(*index)++;
		avl_preorder_aux(node->left, items, index);
		avl_preorder_aux(node->right, items, index);
	}
}

static void avl_postorder_aux(const avl_node *node, data_type *items,
		int *index) {

	if (node != NULL) {
		avl_postorder_aux(node->left, items, index);
		avl_postorder_aux(node->right, items, index);
		data_copy(&items[*index], &node->item);
		(*index)++;
	}
}

static avl_node* avl_insert_aux(avl_node *node, const data_type *item,
bool *inserted) {

	if (node == NULL) {

		node = avl_node_initialize(item);
		if (node != NULL) {
			*inserted = true;
		}

		return node;
	}

	int comparison = data_compare(item, &node->item);

	if (comparison < 0) {

		node->left = avl_insert_aux(node->left, item, inserted);
	} else if (comparison > 0) {

		node->right = avl_insert_aux(node->right, item, inserted);
	} else {

		return node;
	}

	avl_update_height(node);
	node = avl_rebalance(node);

	return node;
}

static bool avl_retrieve_aux(const avl_node *node, const data_type *key,
		data_type *item) {

	if (node == NULL) {
		return false;
	}

	int comparison = data_compare(key, &node->item);

	if (comparison < 0) {
		return avl_retrieve_aux(node->left, key, item);
	} else if (comparison > 0) {
		return avl_retrieve_aux(node->right, key, item);
	} else {
		data_copy(item, &node->item);
		return true;
	}
}

static avl_node* avl_remove_max_aux(avl_node *node, data_type *item) {

	if (node->right == NULL) {
		avl_node *left = node->left;
		data_copy(item, &node->item);
		free(node);
		return left;
	}

	node->right = avl_remove_max_aux(node->right, item);
	avl_update_height(node);
	node = avl_rebalance(node);

	return node;
}

static avl_node* avl_remove_aux(avl_node *node, const data_type *key,
		data_type *item, bool *removed) {

	if (node == NULL) {
		return NULL;
	}

	int comparison = data_compare(key, &node->item);

	if (comparison < 0) {
		node->left = avl_remove_aux(node->left, key, item, removed);

	} else if (comparison > 0) {
		node->right = avl_remove_aux(node->right, key, item, removed);

	} else {
		avl_node *temp_node = NULL;
		data_type item2;

		data_copy(item, &node->item);
		*removed = true;

		if (node->left == NULL && node->right == NULL) {

			free(node);
			return NULL;

		} else if (node->left == NULL) {

			temp_node = node->right;
			free(node);
			return temp_node;

		} else if (node->right == NULL) {

			temp_node = node->left;
			free(node);
			return temp_node;

		} else {

			node->left = avl_remove_max_aux(node->left, &item2);
			data_copy(&node->item, &item2);
		}
	}

	avl_update_height(node);
	node = avl_rebalance(node);

	return node;
}

static avl_node* avl_copy_aux(const avl_node *node) {

	avl_node *copy_node = NULL;

	if (node != NULL) {
		copy_node = malloc(sizeof *copy_node);

		if (copy_node != NULL) {
			data_copy(&copy_node->item, &node->item);
			copy_node->height = node->height;
			copy_node->left = avl_copy_aux(node->left);
			copy_node->right = avl_copy_aux(node->right);
		}
	}

	return copy_node;
}

static void avl_node_counts_aux(const avl_node *node, int *zero, int *one,
		int *two) {

	if (node != NULL) {
		int children = 0;

		if (node->left != NULL) {
			children++;

		}
		if (node->right != NULL) {
			children++;

		}

		if (children == 0) {
			(*zero)++;

		} else if (children == 1) {
			(*one)++;

		} else {
			(*two)++;

		}

		avl_node_counts_aux(node->left, zero, one, two);
		avl_node_counts_aux(node->right, zero, one, two);

	}
}

static AVL_ERROR avl_valid_aux(const avl_node *node, int *height) {

	if (node == NULL) {
		*height = 0;
		return AVL_VALID;
	}

	int left_height = 0;
	int right_height = 0;
	AVL_ERROR result = AVL_VALID;

	if (node->left != NULL
			&& data_compare(&node->left->item, &node->item) >= 0) {
		return AVL_BAD_CHILDREN;

	}
	if (node->right != NULL
			&& data_compare(&node->right->item, &node->item) <= 0) {
		return AVL_BAD_CHILDREN;

	}

	result = avl_valid_aux(node->left, &left_height);
	if (result != AVL_VALID) {
		return result;

	}

	result = avl_valid_aux(node->right, &right_height);
	if (result != AVL_VALID) {
		return result;

	}

	*height = 1 + MAX_HEIGHT(left_height, right_height);

	if (node->height != *height) {
		return AVL_HEIGHT_VIOLATION;

	}

	if (left_height - right_height > 1 || left_height - right_height < -1) {
		return AVL_NOT_BALANCED;

	}

	return AVL_VALID;
}

static bool avl_equal_aux(const avl_node *a, const avl_node *b) {

	if (a == NULL && b == NULL) {
		return true;

	}
	if (a == NULL || b == NULL) {
		return false;

	}
	if (data_compare(&a->item, &b->item) != 0) {
		return false;

	}
	if (a->height != b->height) {
		return false;

	}

	return avl_equal_aux(a->left, b->left) && avl_equal_aux(a->right, b->right);
}

//==================================================================================
// Functions

avl_linked* avl_initialize() {
// Allocate memory to the list header
	avl_linked *source = malloc(sizeof *source);

	if (source) {
		// Initialize the list structure
		source->root = NULL;
		source->count = 0;
	}
// returns NULL if malloc fails
	return source;
}

// frees an AVL.
void avl_destroy(avl_linked **source) {

	// your code here

	if (source != NULL && *source != NULL) {
		avl_destroy_aux(&(*source)->root);
		free(*source);
		*source = NULL;
	}

}

bool avl_empty(const avl_linked *source) {

	// your code here

	return source == NULL || source->count == 0;
}

int avl_count(const avl_linked *source) {

	// your code here

	return source ? source->count : 0;
}

// Copies the contents of a AVL to an array in inorder.
void avl_inorder(const avl_linked *source, data_type *items) {

	// your code here

	int index = 0;

	if (source != NULL && items != NULL) {
		avl_inorder_aux(source->root, items, &index);

	}
}

// Copies the contents of a AVL to an array in preorder.
void avl_preorder(const avl_linked *source, data_type *items) {

	// your code here

	int index = 0;

	if (source != NULL && items != NULL) {
		avl_preorder_aux(source->root, items, &index);

	}
}

// Copies the contents of a AVL to an array in postorder.
void avl_postorder(const avl_linked *source, data_type *items) {

	// your code here

	int index = 0;

	if (source != NULL && items != NULL) {
		avl_postorder_aux(source->root, items, &index);

	}
}

bool avl_insert(avl_linked *source, const data_type *item) {

	// your code here

	bool avl_inserted = false;

	if (source != NULL && item != NULL) {
		source->root = avl_insert_aux(source->root, item, &avl_inserted);

		if (avl_inserted) {
			source->count++;
		}
	}

	return avl_inserted;
}

bool avl_retrieve(const avl_linked *source, const data_type *key,
		data_type *item) {

	// your code here

	if (source == NULL || key == NULL || item == NULL) {
		return false;

	}

	return avl_retrieve_aux(source->root, key, item);
}

bool avl_remove(avl_linked *source, const data_type *key, data_type *item) {

	// your code here

	bool avl_removed = false;

	if (source != NULL && key != NULL && item != NULL) {
		source->root = avl_remove_aux(source->root, key, item, &avl_removed);

		if (avl_removed) {
			source->count--;

		}
	}

	return avl_removed;
}

// Copies source to target.
void avl_copy(avl_linked **target, const avl_linked *source) {

	// your code here

	if (target != NULL) {
		if (*target != NULL) {
			avl_destroy(target);
		}

		if (source != NULL) {
			*target = avl_initialize();

			if (*target != NULL) {
				(*target)->root = avl_copy_aux(source->root);
				(*target)->count = source->count;
			}
		}
	}
}

// Finds the maximum item in a AVL.
bool avl_max(const avl_linked *source, data_type *item) {

	// your code here

	if (source == NULL || source->root == NULL || item == NULL) {
		return false;
	}

	avl_node *node = source->root;

	while (node->right != NULL) {
		node = node->right;

	}

	data_copy(item, &node->item);

	return true;
}

// Finds the minimum item in a AVL.
bool avl_min(const avl_linked *source, data_type *item) {

	// your code here

	if (source == NULL || source->root == NULL || item == NULL) {
		return false;
	}

	avl_node *node = source->root;

	while (node->left != NULL) {
		node = node->left;
	}

	data_copy(item, &node->item);

	return true;
}

void avl_node_counts(const avl_linked *source, int *zero, int *one, int *two) {

	// your code here

	if (zero != NULL) {
		*zero = 0;
	}

	if (one != NULL) {
		*one = 0;
	}

	if (two != NULL) {
		*two = 0;
	}

	if (source != NULL && zero != NULL && one != NULL && two != NULL) {
		avl_node_counts_aux(source->root, zero, one, two);
	}

}

int avl_leaf_count(const avl_linked *source) {

	// your code here

	int zero = 0;
	int a = 0;
	int b = 0;
	avl_node_counts(source, &zero, &a, &b);

	return zero;
}

int avl_one_child_count(const avl_linked *source) {

	// your code here

	int a = 0;
	int one = 0;
	int b = 0;
	avl_node_counts(source, &a, &one, &b);

	return one;
}

int avl_two_child_count(const avl_linked *source) {

	// your code here

	int a = 0;
	int b = 0;
	int two = 0;
	avl_node_counts(source, &a, &b, &two);

	return two;
}

AVL_ERROR avl_valid(const avl_linked *source) {

	// your code here

	int height = 0;

	if (source == NULL) {
		return AVL_VALID;

	}

	return avl_valid_aux(source->root, &height);
}

bool avl_equal(const avl_linked *target, const avl_linked *source) {

	// your code here

	if (target == NULL && source == NULL) {
		return true;

	}

	if (target == NULL || source == NULL) {
		return false;

	}

	if (target->count != source->count) {
		return false;

	}

	return avl_equal_aux(target->root, source->root);
}

/**
 * Private helper function to print contents of BS in preorder.
 *
 * @param to_string - function to print data_type
 * @param node - pointer to avl_node
 */
static void avl_print_aux(avl_node *node) {
	char string[200];

	if (node != NULL) {
		data_string(string, sizeof string, &node->item);
		printf("%s\n", string);
		avl_print_aux(node->left);
		avl_print_aux(node->right);
	}
	return;
}

int avl_error_string(char *string, size_t size, AVL_ERROR error) {
	return snprintf(string, size, avl_errors[error]);
}

void avl_print(const avl_linked *source) {
	printf("  count: %d, height: %d, items:\n", source->count,
			source->root ? source->root->height : 0);
	avl_print_aux(source->root);
	printf("\n");
	return;
}
