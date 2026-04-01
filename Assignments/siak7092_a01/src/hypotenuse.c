/**
 * -------------------------------------
 * @file  hypotenuse.c
 * Assignment 1 Functions Source Code File
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-23
 *
 * -------------------------------------
 */
#include <math.h>

#include "hypotenuse.h"

double hypotenuse(double side1, double side2) {

	// your code here
	double hypotenuse = pow(side1, 2) + pow(side2, 2);

	return hypotenuse;
}
