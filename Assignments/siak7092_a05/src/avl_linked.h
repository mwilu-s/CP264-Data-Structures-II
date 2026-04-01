/** @file  avl_linked.h
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 * DO NOT CHANGE CONTENTS
 */
#ifndef AVL_LINKED_H_
#define AVL_LINKED_H_

// ==============================================================================================
// Includes

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "data.h"

// ==============================================================================================
// Structures

/**
 * AVL validation enum
 *
 * AVL_VALID - the AVL is valid
 * AVL_BAD_CHILDREN - the AVL violates the AVL rule in terms of parent/child values
 * AVL_HEIGHT_VIOLATION - the AVL violates the AVL rule in terms of parent/child heights
 * AVL_NOT_BALANCED - the AVL is not balanced
 */
typedef enum AVL_ERROR {
    AVL_VALID, AVL_BAD_CHILDREN, AVL_HEIGHT_VIOLATION, AVL_NOT_BALANCED
} AVL_ERROR;

/**
 * String versions of error enums.
 */
extern const char *const avl_errors[];

/**
 * AVL node
 */
typedef struct AVL_NODE {
/** Node data */
    data_type item;
/** Height of the current node */
    int height;
/** Pointer to the left child */
    struct AVL_NODE *left;
/** Pointer to the right child */
    struct AVL_NODE *right;
} avl_node;

/**
 * AVL header
 */
typedef struct {
/** Pointer to the root node of the AVL */
    avl_node *root;
/** Number of items in AVL */
    int count;
} avl_linked;

//==================================================================================
// Prototypes

/**
 * Initializes an AVL.
 *
 * @return pointer to an AVL
 */
avl_linked* avl_initialize();

/**
 * Frees all parts of an AVL.
 *
 * @param source - pointer to an AVL
 */
void avl_destroy(avl_linked **source);

/**
 * Determines if source is empty.
 *
 * @param source - pointer to an AVL
 * @return - true if source empty, false otherwise
 */
bool avl_empty(const avl_linked *source);

/**
 * Returns number of items in source.
 *
 * @param source - pointer to an AVL
 * @return - number of items in AVL
 */
int avl_count(const avl_linked *source);

/**
 * Inserts a copy of item into source. Values in source must be unique.
 * Returns true if new item inserted, false if memory cannot be allocated
 * or item is already in source.
 *
 * @param source - pointer to an AVL Pointer to an AVL.
 * @param item - pointer to the item to push
 * @return - true if item inserted, false otherwise
 */
bool avl_insert(avl_linked *source, const data_type *item);

/**
 * Removes and returns a value matching key in source into item.
 *
 * @param source - pointer to an AVL
 * @param key - key value to search for
 * @param item - pointer to copy of the item removed
 * @return - true if item removed, false otherwise (key not found)
 */
bool avl_retrieve(const avl_linked *source, const data_type *key, data_type *item);

/**
 * Removes a value matching key in an AVL.
 *
 * @param source - pointer to an AVL
 * @param key - key value to search for
 * @param item - pointer to the item removed
 * @return - true if item removed, false otherwise (key not found)
 */
bool avl_remove(avl_linked *source, const data_type *key, data_type *item);

/**
 * Copies source to target.
 *
 * @param target - pointer to an AVL
 * @param source - pointer to an AVL
 */
void avl_copy(avl_linked **target, const avl_linked *source);

/**
 * Copies the contents of an AVL to an array in inorder.
 *
 * @param source - pointer to an AVL
 * @param items - array of items: length must be at least size of AVL
 */
void avl_inorder(const avl_linked *source, data_type *items);

/**
 * Copies the contents of source to an array in preorder.
 *
 * @param source - pointer to an AVL
 * @param items - array of items: length must be at least the count of items in source
 */
void avl_preorder(const avl_linked *source, data_type *items);

/**
 * Copies the contents of a tree to an array in postorder.
 *
 * @param source - pointer to an AVL
 * @param items - array of items: length must be at least size of AVL
 */
void avl_postorder(const avl_linked *source, data_type *items);

/**
 * Finds the maximum item in an AVL.
 *
 * @param source - pointer to an AVL
 * @param item - pointer to copy of maximum item
 * @return - true if a maximum value is found, false otherwise (list is empty)
 */
bool avl_max(const avl_linked *source, data_type *item);

/**
 * Finds the minimum item in an AVL.
 *
 * @param source - pointer to an AVL
 * @param item - pointer to copy of minimum item
 * @return - true if a minimum value is found, false otherwise (list is empty)
 */
bool avl_min(const avl_linked *source, data_type *item);

/**
 * Finds the number of leaf nodes in a tree.
 *
 * @param source - pointer to an AVL
 * @return - count of nodes with no children.
 */
int avl_leaf_count(const avl_linked *source);

/**
 * Finds the number of nodes with one child in a tree.
 *
 * @param source - pointer to an AVL
 * @return - count of nodes with one child.
 */
int avl_one_child_count(const avl_linked *source);

/**
 * Finds the number of nodes with two children in a tree.
 *
 * @param source - pointer to an AVL
 * @return - count of nodes with two children
 */
int avl_two_child_count(const avl_linked *source);

/**
 * Determines the number of nodes with zero, one, and two children.
 * (May not call avl_leaf_count, avl_one_child_count, or avl_two_child_count.)
 *
 * @param source - pointer to an AVL
 * @param zero - count of leaf nodes (no children)
 * @param one - count of nodes with one child
 * @param two - count of nodes with two children
 */
void avl_node_counts(const avl_linked *source, int *zero, int *one, int *two);

/**
 * Determines whether source is a valid AVL.
 *
 * @param source - pointer to an AVL
 * @return - AVL_ERROR code
 */
AVL_ERROR avl_valid(const avl_linked *source);

/**
 * Determines if two trees contain same data in same configuration.
 *
 * @param target - pointer to an AVL
 * @param source - pointer to an AVL
 * @return - true if target is identical to source, false otherwise
 */
bool avl_equal(const avl_linked *target, const avl_linked *source);

/**
 * Returns a string version of an AVL error.
 *
 * @param string - destination string
 * @param size - maximum size of destination string
 * @param source - pointer to source data
 * @return - number of characters stored in string
 */
int avl_error_string(char *string, size_t size, AVL_ERROR error);

/**
 * Prints the items in an AVL in preorder.
 *
 * @param source - pointer to an AVL
 */
void avl_print(const avl_linked *source);

#endif /* AVL_LINKED_H_ */
