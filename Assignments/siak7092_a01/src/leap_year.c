/**
 * -------------------------------------
 * @file  leap_year.c
 * Assignment 1 Functions Header File
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-23
 *
 * -------------------------------------
 */
#include "leap_year.h"

bool leap_year(int year) {

	// your code here

	bool is_leap = true;

	if (year % 4 == 0) {

		if (year % 100 == 0 && year % 400 != 0) {
			is_leap = false;
		}
	} else {
		is_leap = false;
	}

	return is_leap;
}
