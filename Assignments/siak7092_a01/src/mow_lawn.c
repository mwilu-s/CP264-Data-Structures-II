/**
 * -------------------------------------
 * @file  mow_lawn.c
 * Assignment 1 Functions Source Code File
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-23
 *
 * -------------------------------------
 */
#include <math.h>

#include "mow_lawn.h"

int mow_lawn(double width, double length, double speed) {

	// your code here

	int time = (int) ceil((width * length) / speed);

	return time;
}
