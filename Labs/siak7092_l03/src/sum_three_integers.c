/**
 * -------------------------------------
 * @file  functions.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-30
 *
 * -------------------------------------
 */
#include "functions.h"

int sum_three_integers(void) {

	// your code here
	int num1, num2, num3;
	int num_sum = 0;
	char c;

	while (1) {
		printf("Enter three comma-separated integers: ");
		if (scanf("%d,%d,%d%c", &num1, &num2, &num3, &c) == 4 && c == '\n') {
			num_sum = num1 + num2 + num3;
			break;
		} else {
			printf("The integers were not properly entered.\n");
			while (getchar() != '\n')
				;
		}
	}

	return num_sum;
}
