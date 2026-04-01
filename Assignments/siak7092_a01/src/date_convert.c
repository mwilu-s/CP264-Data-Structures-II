/**
 * -------------------------------------
 * @file  date_convert.c
 * Assignment 1 Functions Source Code File
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-01-23
 *
 * -------------------------------------
 */
#include <math.h>

#include "date_convert.h"

int date_convert(int date_number) {

	// your code here

	int day = date_number / 1000000;
	int month = (date_number / 10000) % 100;
	int year = date_number % 10000;

	int new_date = year * 10000 + month * 100 + day;

	return new_date;
}
