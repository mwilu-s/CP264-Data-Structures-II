/** @file  food_utilities.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-02-06
 *
 * -------------------------------------
 */
#include "food_utilities.h"

// ==============================================================================================
// Functions

void food_array_init(food_array *source) {

	// your code here

	source->capacity = FOODS_CAPACITY;
	source->count = 0;

}

void food_get(food_struct *source) {

	// your code here

	int origin, calories;
	char buf[LINE_LENGTH], veg[LINE_LENGTH];

	printf("Enter food name: ");
	fgets(buf, LINE_LENGTH, stdin);
	buf[strcspn(buf, "\n")] = '\0';

	printf("Enter origin id: ");
	fgets(veg, LINE_LENGTH, stdin);
	origin = atoi(veg);

	printf("Is vegetarian (true/false): ");
	fgets(veg, LINE_LENGTH, stdin);
	veg[strcspn(veg, "\n")] = '\0';

	printf("Enter calories: ");
	fgets(buf, LINE_LENGTH, stdin);
	calories = atoi(buf);

	food_init(source, buf, origin, strcmp(veg, "true") == 0, calories);

}

bool food_read(food_struct *source, const char *line) {

	// your code here
	char *token, buf[LINE_LENGTH];
	int field = 0;

	strncpy(buf, line, LINE_LENGTH - 1);
	buf[LINE_LENGTH - 1] = '\0';
	token = strtok(buf, "|");

	while (token != NULL) {
		if (field == 0) {
			strncpy(source->name, token, NAME_LENGTH - 1);
			source->name[NAME_LENGTH - 1] = '\0';
		} else if (field == 1) {
			source->origin = atoi(token);
		} else if (field == 2) {

			source->is_vegetarian = (strcmp(token, "true") == 0);

		} else if (field == 3) {

			source->calories = atoi(token);
		}

		field++;
		token = strtok(NULL, "|");
	}

	return field == FOOD_FIELDS;
}

void foods_read(FILE *fp, food_array *source) {

	// your code here

	char line[LINE_LENGTH];
	food_struct fs;
	food_array_init(source);

	while (fgets(line, LINE_LENGTH, fp) != NULL) {
		if (food_read(&fs, line)) {
			source->items[source->count] = fs;
			source->count++;
		}
	}

}

void food_write(FILE *fp, const food_struct *source) {

	// your code here

	fprintf(fp, "%s|%d|%s|%d\n", source->name, source->origin,
			BOOL_STR(source->is_vegetarian), source->calories);

}

void foods_write(FILE *fp, const food_array *source) {

	// your code here

	for (int loop = 0; loop < source->count; loop++) {
		food_write(fp, &source->items[loop]);
	}
}

void foods_get_vegetarian(const food_array *source, food_array *target) {

	// your code here

	food_array_init(target);

	for (int loop = 0; loop < source->count; loop++) {
		if (source->items[loop].is_vegetarian) {
			target->items[target->count] = source->items[loop];
			target->count++;
		}
	}

}

void foods_get_origin(const food_array *source, food_array *target, int origin) {

	// your code here

	food_array_init(target);

	for (int loop = 0; loop < source->count; loop++) {
		if (source->items[loop].origin == origin) {
			target->items[target->count] = source->items[loop];
			target->count++;
		}
	}
}
