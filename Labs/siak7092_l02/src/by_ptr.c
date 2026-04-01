/**
 * -------------------------------------
 * @file  by_ptr.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-23
 *
 * -------------------------------------
 */
#include "by_ptr.h"

void fill_values_by_ptr(int *values, int size) {

	for (int i = 0; i < size; i++) {
		*(values + i) = i + 1;
	}
}

void fill_squares_by_ptr(int *values, long int *squares, int size) {

	// your code here

	for (int loop = 0; loop < size; loop++) {
		*(squares + loop) = (long int) (*(values + loop)) * (*(values + loop));
	}

}

void print_by_ptr(int *values, long int *squares, int size) {

	// your code here

	printf("Value  Square\n");
	printf("-----  ----------\n");

	for (int loop = 0; loop < size; loop++) {
		printf("%5d  %10ld\n", *(values + loop), *(squares + loop));
	}

}
