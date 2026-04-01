/** @file  strings_with_substring.c
 * -------------------------------------
 * @author Mwilu Siakachoma, 169107092, siak7092@mylaurier.ca
 *
 * @version 2026-02-06
 *
 * -------------------------------------
 */
#include "functions.h"

void strings_with_substring(strings_array *source, char *substr) {

	// your code here

	for (int loop = 0; loop < source->count; loop++) {
		char *str = source->strings[loop];
		int flag = 0, index1 = 0, index2 = 0;

		while (str[index1] != '\0') {

			while (str[index1 + index2] == substr[index2]
					&& substr[index2] != '\0') {
				index2++;
			}

			if (substr[index2] == '\0') {
				flag = 1;
				break;
			}

			index2 = 0;
			index1++;
		}

		if (flag) {
			printf("%s\n", str);
		}

	}

}
