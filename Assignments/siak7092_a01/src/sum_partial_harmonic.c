/**
 * -------------------------------------
 * @file  sum_partial_harmonic.c
 * Assignment 1 Functions Source Code File
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-23
 *
 * -------------------------------------
 */
#include "sum_partial_harmonic.h"

double sum_partial_harmonic(int n) {

	// your code here
	double sum = 0.0;

	for (int loop = 1; loop <= n; loop++) {
		sum += 1.0 / loop;
	}

	return sum;
}
