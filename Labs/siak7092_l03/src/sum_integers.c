/**
 * -------------------------------------
 * @file  sum_integers.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2025-01-30
 *
 * -------------------------------------
 */
#include "functions.h"

int sum_integers(void) {

	// your code here
	int user_input;
	int num_sum = 0;
	printf("Enter integers, one per line: ");

	while (scanf("%d", &user_input) == 1) {
		num_sum += user_input;
	}

	return num_sum;
}
