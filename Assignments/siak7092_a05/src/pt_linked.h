/** @file  pt_linked.h
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 * DO NOT CHANGE CONTENTS
 */
#ifndef PT_LINKED_H_
#define PT_LINKED_H_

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
 * PT validation enum
 *
 * PT_VALID - the PT is valid
 * PT_BAD_CHILDREN - the PT violates the PT rule in terms of parent/child values
 * PT_HEIGHT_VIOLATION - the PT violates the PT rule in terms of parent/child heights
 * PT_BAD_COUNTS - the PT has bad counts
 */
typedef enum PT_ERROR {
    PT_VALID, PT_BAD_CHILDREN, PT_HEIGHT_VIOLATION, PT_BAD_COUNTS
} PT_ERROR;

/**
 * String versions of error enums.
 */
extern const char *const pt_errors[];

typedef struct PT_NODE {
/** Node data */
    data_type item;
/** Height of the current node */
    int height;
/** Count of how many times data is accessed */
    int count;
/** Pointer to the left child */
    struct PT_NODE *left;
/** Pointer to the right child */
    struct PT_NODE *right;
} pt_node;

typedef struct pt {
/** Pointer to the root node of the PT */
    pt_node *root;
/** Number of items in PT */
    int count;
} pt_linked;

//==================================================================================
// Prototypes

/**
 * Initializes a PT.
 *
 * @return - pointer to a PT
 */
pt_linked* pt_initialize();

/**
 * Destroys a PT. All nodes in source are freed and set to NULL.
 * Header node is freed and set to NULL.
 *
 * @param source - pointer to a PT
 */
void pt_destroy(pt_linked **source);

/**
 * Determines if source is empty.
 *
 * @param source - pointer to a PT
 * @return - true if source empty, false otherwise
 */
bool pt_empty(const pt_linked *source);

/**
 * Returns number of items in source.
 *
 * @param source - pointer to a PT
 * @return - number of items in PT
 */
int pt_count(const pt_linked *source);

/**
 * Inserts a copy of item into source. If item already in source,
 * node count for item incremented.
 * Returns true if item inserted, false if memory cannot be allocated.
 *
 * @param source - pointer to a PT Pointer to a PT.
 * @param item - pointer to the item to push
 * @return - true if item inserted, false otherwise
 */
bool pt_insert(pt_linked *source, const data_type *item);

/**
 * Retrieves a copy of a value matching key in source into item.
 *
 * @param source - pointer to a PT
 * @param key - key value to search for
 * @param item - pointer to copy of the item retrieved
 * @return - true if item retrieved, false otherwise (key not found)
 */
bool pt_retrieve(pt_linked *source, const data_type *key, data_type *item);

/**
 * Copies the contents of source to an array in preorder.
 *
 * @param source - pointer to a PT
 * @param items - array of items: length must be at least the count of items in source
 */
void pt_preorder(const pt_linked *source, data_type *items);

/**
 * Determines whether or not source is a valid PT.
 *
 * @param source - pointer to a PT
 * @return - PT_ERROR code
 */
PT_ERROR pt_valid(const pt_linked *source);

/**
 * Returns a string version of a PT error.
 *
 * @param string - destination string
 * @param size - maximum size of destination string
 * @param source - pointer to source data
 * @return - number of characters stored in string
 */
int pt_error_string(char *string, size_t size, PT_ERROR error);

/**
 * Prints the items in source in preorder.
 *
 * @param source - pointer to a PT
 */
void pt_print(const pt_linked *source);

#endif /* PT_LINKED_H_ */
