/**
 * -------------------------------------
 * @file  sum_even.c
 * Assignment 1 Functions Source Code File
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-23
 *
 * -------------------------------------
 */
#include "sum_even.h"

int sum_even(int n) {

	// your code here

	int num_sum = 0;

	for (int loop = 2; loop <= n; loop += 2) {
		num_sum += loop;
	}

	return num_sum;
}
