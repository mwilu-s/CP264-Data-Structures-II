/** @file  bst_linked.c
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 */
#include "bst_linked.h"

// Macro for comparing node heights
#define MAX_HEIGHT(a,b) ((a) > (b) ? a : b)

//==================================================================================
// Private Helper Functions

/**
 * Private helper function to print contents of BST in preorder.
 *
 * @param node - pointer to bst_node
 */
static void bst_print_aux(bst_node *node) {
	char string[200];

	if (node != NULL) {
		data_string(string, sizeof string, &node->item);
		printf("%s, ", string);
		bst_print_aux(node->left);
		bst_print_aux(node->right);
	}
	return;
}

/**
 * Initializes a new BST node with a copy of item.
 *
 * @param item - pointer to the value to copy to the node
 * @return - a pointer to a new BST node, NULL if memory not allocated
 */
static bst_node* bst_node_initialize(const data_type *item) {
	bst_node *node = malloc(sizeof *node);

	if (node != NULL) {
		data_copy(&node->item, item);
		node->height = 1;
		node->left = NULL;
		node->right = NULL;
	}
	return node;
}

/**
 * Determines the height of node - empty nodes have a height of 0.
 *
 * @param node - pointer to a BST node
 * @return - the height of the current node
 */
static int bst_node_height(const bst_node *node) {
	int height = 0;

	if (node != NULL) {
		height = node->height;
	}
	return height;
}

/**
 * Updates the height of a node. Its height is the max of the heights of its
 * child nodes, plus 1.
 *
 * @param node - pointer to a BST node
 */
static void bst_update_height(bst_node *node) {
	int left_height = bst_node_height(node->left);
	int right_height = bst_node_height(node->right);

	node->height = MAX_HEIGHT(left_height, right_height) + 1;
	return;
}

/**
 * Inserts a copy of item into source. Insertion must preserve the BST definition.
 * item may appear only once in source.
 *
 * @param source - pointer to a BST
 * @param node - pointer to a BST node
 * @param item - the item to insert
 * @return - true if item inserted, false otherwise
 */
static bool bst_insert_aux(bst_linked *source, bst_node **node,
		const data_type *item) {
	bool inserted = false;

	if (*node == NULL) {
		// Base case: add a new node containing the item.
		*node = bst_node_initialize(item);
		source->count += 1;
		inserted = true;
	} else {
		// Compare the node data_type against the new item.
		int comp = data_compare(item, &(*node)->item);

		if (comp < 0) {
			// General case: check the left subsource.
			inserted = bst_insert_aux(source, &(*node)->left, item);
		} else if (comp > 0) {
			// General case: check the right subsource.
			inserted = bst_insert_aux(source, &(*node)->right, item);
		}
	}
	if (inserted) {
		// Update the node height if any of its children have been changed.
		bst_update_height(*node);
	}
	return inserted;
}

// other auxiliary functions here

static void bst_destroy_aux(bst_node **node) {
	if (*node != NULL) {
		bst_destroy_aux(&(*node)->left);
		bst_destroy_aux(&(*node)->right);
		free(*node);
		*node = NULL;
	}
}

static void bst_inorder_aux(const bst_node *node, data_type *items, int *index) {
	if (node != NULL) {
		bst_inorder_aux(node->left, items, index);
		data_copy(&items[*index], &node->item);
		*index += 1;
		bst_inorder_aux(node->right, items, index);
	}
}

static void bst_preorder_aux(const bst_node *node, data_type *items, int *index) {
	if (node != NULL) {
		data_copy(&items[*index], &node->item);
		*index += 1;
		bst_preorder_aux(node->left, items, index);
		bst_preorder_aux(node->right, items, index);
	}
}

static void bst_postorder_aux(const bst_node *node, data_type *items,
		int *index) {
	if (node != NULL) {
		bst_postorder_aux(node->left, items, index);
		bst_postorder_aux(node->right, items, index);
		data_copy(&items[*index], &node->item);
		*index += 1;

	}
}

static bst_node* bst_max_node(bst_node *node) {
	while (node != NULL && node->right != NULL) {
		node = node->right;
	}
	return node;
}

static bool bst_remove_aux(bst_node **node, const data_type *key,
		data_type *item) {
	bool removed = false;

	if (*node != NULL) {
		int comparison = data_compare(key, &(*node)->item);

		if (comparison < 0) {
			removed = bst_remove_aux(&(*node)->left, key, item);

		} else if (comparison > 0) {
			removed = bst_remove_aux(&(*node)->right, key, item);

		} else {
			removed = true;
			data_copy(item, &(*node)->item);

			if ((*node)->left == NULL && (*node)->right == NULL) {
				free(*node);
				*node = NULL;

			} else if ((*node)->left == NULL) {
				bst_node *node2 = *node;
				*node = (*node)->right;
				free(node2);

			} else if ((*node)->right == NULL) {
				bst_node *node2 = *node;
				*node = (*node)->left;
				free(node2);

			} else {
				bst_node *prev = bst_max_node((*node)->left);
				data_type item2;

				data_copy(&(*node)->item, &prev->item);
				bst_remove_aux(&(*node)->left, &prev->item, &item2);
			}
		}

		if (*node != NULL) {
			bst_update_height(*node);
		}
	}

	return removed;
}

static bst_node* bst_copy_aux(const bst_node *source_node) {
	bst_node *new_node = NULL;

	if (source_node != NULL) {
		new_node = bst_node_initialize(&source_node->item);

		if (new_node != NULL) {
			new_node->height = source_node->height;
			new_node->left = bst_copy_aux(source_node->left);
			new_node->right = bst_copy_aux(source_node->right);
		}

	}

	return new_node;
}

static bool bst_max_aux(const bst_node *node, data_type *item) {
	bool foundMax = false;

	if (node != NULL) {
		while (node->right != NULL) {
			node = node->right;

		}

		data_copy(item, &node->item);
		foundMax = true;
	}

	return foundMax;
}

static bool bst_min_aux(const bst_node *node, data_type *item) {
	bool foundMin = false;

	if (node != NULL) {
		while (node->left != NULL) {
			node = node->left;

		}

		data_copy(item, &node->item);
		foundMin = true;
	}

	return foundMin;
}

static int bst_leaf_count_aux(const bst_node *node) {
	int count = 0;

	if (node != NULL) {
		if (node->left == NULL && node->right == NULL) {
			count = 1;

		} else {
			count = bst_leaf_count_aux(node->left)
					+ bst_leaf_count_aux(node->right);
		}
	}

	return count;
}

static int bst_one_child_count_aux(const bst_node *node) {
	int count = 0;

	if (node != NULL) {
		if ((node->left == NULL && node->right != NULL)
				|| (node->left != NULL && node->right == NULL)) {
			count = 1;

		}
		count += bst_one_child_count_aux(node->left);
		count += bst_one_child_count_aux(node->right);
	}

	return count;
}

static int bst_two_child_count_aux(const bst_node *node) {
	int count = 0;

	if (node != NULL) {
		if (node->left != NULL && node->right != NULL) {
			count = 1;
		}
		count += bst_two_child_count_aux(node->left);
		count += bst_two_child_count_aux(node->right);
	}

	return count;
}

static void bst_node_counts_aux(const bst_node *node, int *zero, int *one,
		int *two) {
	if (node != NULL) {
		if (node->left == NULL && node->right == NULL) {
			*zero += 1;
		} else if ((node->left == NULL && node->right != NULL)
				|| (node->left != NULL && node->right == NULL)) {
			*one += 1;
		} else {
			*two += 1;
		}

		bst_node_counts_aux(node->left, zero, one, two);
		bst_node_counts_aux(node->right, zero, one, two);
	}
}

static bool bst_balanced_aux(const bst_node *node) {
	bool balanced = true;

	if (node != NULL) {
		int leftH = bst_node_height(node->left);
		int rightH = bst_node_height(node->right);
		int difference = leftH - rightH;

		if (difference < 0) {
			difference = -difference;
		}

		if (difference > 1) {
			balanced = false;

		} else {
			balanced = bst_balanced_aux(node->left)
					&& bst_balanced_aux(node->right);
		}
	}
	return balanced;
}

static bool bst_valid_aux(const bst_node *node, const bst_node *min,
		const bst_node *max) {
	bool valid = true;

	if (node != NULL) {
		int leftH = bst_node_height(node->left);
		int rightH = bst_node_height(node->right);
		int expectedH = MAX_HEIGHT(leftH, rightH) + 1;

		if ((min != NULL && data_compare(&node->item, &min->item) <= 0)
				|| (max != NULL && data_compare(&node->item, &max->item) >= 0)
				|| node->height != expectedH) {
			valid = false;
		} else {
			valid = bst_valid_aux(node->left, min, node)
					&& bst_valid_aux(node->right, node, max);
		}
	}

	return valid;
}

static bool bst_equal_aux(const bst_node *target_node,
		const bst_node *source_node) {
	bool equal = false;

	if (target_node == NULL && source_node == NULL) {
		equal = true;
	} else if (target_node != NULL && source_node != NULL) {
		equal = (data_compare(&target_node->item, &source_node->item) == 0)
				&& bst_equal_aux(target_node->left, source_node->left)
				&& bst_equal_aux(target_node->right, source_node->right);
	}

	return equal;
}

//==================================================================================
// Functions

bst_linked* bst_initialize() {
	// Allocate memory to the list header
	bst_linked *source = malloc(sizeof *source);

	if (source) {
		// Initialize the list structure
		source->root = NULL;
		source->count = 0;
	}
	// returns NULL if malloc fails
	return source;
}

void bst_destroy(bst_linked **source) {

	// your code here

	if (source != NULL && *source != NULL) {
		bst_destroy_aux(&(*source)->root);
		free(*source);
		*source = NULL;
	}
}

bool bst_empty(const bst_linked *source) {

	// your code here

	return source->root == NULL;
}

int bst_count(const bst_linked *source) {

	// your code here

	return source->count;
}

void bst_inorder(const bst_linked *source, data_type *items) {

	// your code here

	int i = 0;
	bst_inorder_aux(source->root, items, &i);

}

void bst_preorder(const bst_linked *source, data_type *items) {

	// your code here

	int i = 0;
	bst_preorder_aux(source->root, items, &i);

}

void bst_postorder(const bst_linked *source, data_type *items) {

	// your code here

	int i = 0;
	bst_postorder_aux(source->root, items, &i);

}

bool bst_insert(bst_linked *source, const data_type *item) {
	return bst_insert_aux(source, &(source->root), item);
}

bool bst_retrieve(const bst_linked *source, const data_type *key,
		data_type *item) {

	// your code here

	bst_node *node = source->root;
	bool foundNode = false;

	while (node != NULL && !foundNode) {
		int comparison = data_compare(key, &node->item);

		if (comparison < 0) {
			node = node->left;

		} else if (comparison > 0) {
			node = node->right;

		} else {
			data_copy(item, &node->item);
			foundNode = true;
		}
	}

	return foundNode;
}

bool bst_remove(bst_linked *source, const data_type *key, data_type *item) {

	// your code here

	bool removed = bst_remove_aux(&source->root, key, item);

	if (removed) {
		source->count -= 1;

	}

	return removed;
}

bool bst_copy(bst_linked **target, const bst_linked *source) {

	// your code here

	bool copyNode = false;

	if (target != NULL && source != NULL) {
		*target = bst_initialize();

		if (*target != NULL) {
			(*target)->root = bst_copy_aux(source->root);
			(*target)->count = source->count;
			copyNode = true;
		}
	}

	return copyNode;
}

bool bst_max(const bst_linked *source, data_type *item) {

	// your code here

	return bst_max_aux(source->root, item);
}

bool bst_min(const bst_linked *source, data_type *item) {

	// your code here

	return bst_min_aux(source->root, item);
}

int bst_leaf_count(const bst_linked *source) {

	// your code here

	return bst_leaf_count_aux(source->root);
}

int bst_one_child_count(const bst_linked *source) {

	// your code here

	return bst_one_child_count_aux(source->root);
}

int bst_two_child_count(const bst_linked *source) {

	// your code here

	return bst_two_child_count_aux(source->root);
}

void bst_node_counts(const bst_linked *source, int *zero, int *one, int *two) {

	// your code here

	*zero = 0, *one = 0, *two = 0;
	bst_node_counts_aux(source->root, zero, one, two);

}

bool bst_balanced(const bst_linked *source) {

	// your code here

	return bst_balanced_aux(source->root);
}

bool bst_valid(const bst_linked *source) {

	// your code here

	return bst_valid_aux(source->root, NULL, NULL);
}

bool bst_equal(const bst_linked *target, const bst_linked *source) {

	// your code here

	bool equal = false;

	if (target->count == source->count) {
		equal = bst_equal_aux(target->root, source->root);
	}

	return equal;
}

void bst_print(const bst_linked *source) {
	// can print root height only if root is not NULL
	printf("  count: %d, height: %d, items:\n{", source->count,
			source->root ? source->root->height : 0);
	bst_print_aux(source->root);
	printf("}\n");
	return;
}
