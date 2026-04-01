/**
 * -------------------------------------
 * @file  falling_time.c
 * Assignment 1 Functions Source Code File
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-23
 *
 * -------------------------------------
 */
#include <math.h>

#include "falling_time.h"

int falling_time(int distance) {

	// your code here

	int fallTime = sqrt((2 * distance) / GRAVITY_ACCEL);

	return fallTime;
}
