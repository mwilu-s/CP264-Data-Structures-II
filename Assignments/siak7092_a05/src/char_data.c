/** @file  char_data.c
 * -------------------------------------
 * @author David Brown, 123456789, dbrown@wlu.ca
 *
 * @version 2025-09-01
 *
 * -------------------------------------
 */
// ==============================================================================================
// Includes
#include "char_data.h"

// ==============================================================================================
// Functions

void char_copy(char_struct *target, const char_struct *source) {
    target->value = source->value;
    return;

}

int char_string(char *string, size_t size, const char_struct *source) {
    return snprintf(string, size, "'%c'", source->value);
}

int char_compare(const char_struct *source, const char_struct *target) {
    int result = 0;

    if(source->value < target->value) {
        result = -1;
    } else if(source->value > target->value) {
        result = 1;
    }
    return result;
}
