/**
 * -------------------------------------
 * @file  feet_to_acres.c
 * Assignment 1 Functions Source Code File
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-23
 *
 * -------------------------------------
 */
#include <math.h>

#include "feet_to_acres.h"

double feet_to_acres(int square_feet) {

	// your code here

	double acres = square_feet / FEET_PER_ACRE;

	return acres;
}

