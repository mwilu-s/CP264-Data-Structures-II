/** @file  food.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-02-06
 *
 * -------------------------------------
 */
#include "food.h"

// ==============================================================================================
// Constants

/**
 * Defines an array of strings for possible origins.
 * const keyword means array and contents cannot be changed.
 * Requires:
 * extern const char *const ORIGINS[];
 * extern const int ORIGINS_COUNT;
 * in header file so all other files are aware these exist.
 */
const char *const ORIGINS[] = { "Canadian", "Chinese", "Indian", "Ethiopian",
		"Mexican", "Greek", "Japanese", "Italian", "American", "Scottish",
		"New Zealand", "English" };
// Calculates size of ORIGINS array.
const int ORIGINS_COUNT = sizeof ORIGINS / sizeof *ORIGINS;

// ==============================================================================================
// Functions

void food_init(food_struct *food, const char *const name, int origin,
bool is_vegetarian, int calories) {

	// your code here

	strncpy(food->name, name, NAME_LENGTH - 1);
	food->name[NAME_LENGTH - 1] = '\0';

	food->origin = origin;
	food->is_vegetarian = is_vegetarian;
	food->calories = calories;

}

int food_compare(const food_struct *source, const food_struct *target) {

	// your code here

	int comparison = strcmp(source->name, target->name);

	if (comparison == 0) {
		comparison = source->origin - target->origin;
	}

	return comparison;
}

void food_copy(food_struct *target, const food_struct *source) {

	// your code here

	strcpy(target->name, source->name);
	target->origin = source->origin;
	target->is_vegetarian = source->is_vegetarian;
	target->calories = source->calories;

}

int food_string(char *string, size_t size, const food_struct *food) {

	// your code here

	int num_chars = 0;

	num_chars += snprintf(string + num_chars, size - num_chars, "%-*s %s\n",
	HEADER_WIDTH, NAME_HEADER, food->name);
	num_chars += snprintf(string + num_chars, size - num_chars, "%-*s %s\n",
	HEADER_WIDTH, ORIGIN_HEADER, ORIGINS[food->origin]);
	num_chars += snprintf(string + num_chars, size - num_chars, "%-*s %s\n",
	HEADER_WIDTH, VEG_HEADER, BOOL_STR(food->is_vegetarian));
	num_chars += snprintf(string + num_chars, size - num_chars, "%-*s %d\n",
	HEADER_WIDTH, CALORIES_HEADER, food->calories);

	return num_chars;
}

int food_key(char *string, size_t size, const food_struct *food) {

	// your code here
	int num_chars = snprintf(string, size, "%s, %s", food->name,
			ORIGINS[food->origin]);

	return num_chars;
}

int food_hash(const food_struct *source) {

	// your code here
	int hash_value = 0;

	for (int loop = 0; source->name[loop] != '\0'; loop++) {
		hash_value += source->name[loop];
	}

	return hash_value;
}

int origins_menu(char *string, size_t size) {

	// your code here

	int num_chars = 0;
	num_chars += snprintf(string + num_chars, size - num_chars, "Origins\n");

	for (int loop = 0; loop < ORIGINS_COUNT; loop++) {
		num_chars += snprintf(string + num_chars, size - num_chars, "%2d: %s\n",
				loop, ORIGINS[loop]);
	}

	return num_chars;
}
