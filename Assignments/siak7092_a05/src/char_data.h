/** @file  char_data.h
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 * DO NOT CHANGE CONTENTS
 */
#ifndef CHAR_DATA_H_
#define CHAR_DATA_H_

// ==============================================================================================
// Includes

#include <stdio.h>
#include <stdlib.h>

// ==============================================================================================
// Definitions

#define DATA_STRING_SIZE 12

// ==============================================================================================
// Structures

typedef struct {
    char value;
} char_struct;

// ==============================================================================================
// Prototypes

/**
 * Copies source string to target char.
 *
 * @param target - pointer to target char
 * @param source - pointer to source char
 */
void char_copy(char_struct *target, const char_struct *source);

/**
 * Create a formatted string of a char
 *
 * @param string - destination char.
 * @param size - maximum size of destination char
 * @param source - pointer to char
 * @return - number of characters in string
 */
int char_string(char *string, size_t size, const char_struct *source);

/**
 * Compares two chars.
 *
 * @param source - pointer to char
 * @param target - pointer to char
 * @return - 0 if source == target, < 0 if source < target, > 0 if source > target.
 */
int char_compare(const char_struct *source, const char_struct *target);

#endif /* CHAR_DATA_H_ */
