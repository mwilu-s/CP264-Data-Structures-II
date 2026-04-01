/**
 * -------------------------------------
 * @file  int_array_read.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-30
 *
 * -------------------------------------
 */
#include "functions.h"

void int_array_read(int *array, int size) {

	// your code here

	int index = 0;
	printf("Enter %d values for an array of int.\n", size);

	while (index < size) {
		printf("Value for index %d: ", index);

		if (scanf("%d", &array[index]) == 1) {
			index++;
		} else {
			printf("Not a valid integer\n");
			while (getchar() != '\n')
				;
		}
	}

}
