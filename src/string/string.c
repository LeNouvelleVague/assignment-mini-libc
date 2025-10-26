// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	int i = 0;
	for (; source[i] != '\0'; i++) {
		destination[i] = source[i];
	}
	destination[i] = '\0';

	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	for (int i = 0; i < len; i++) {
		destination[i] = source[i];
	}
	return destination;
}

char *strcat(char *destination, const char *source)
{
	int len = strlen(destination), i = 0;
	for (; source[i] != '\0'; i++) {
		destination[i + len] = source[i];
	}
	destination[len + i] = '\0';

	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	int len_dest = strlen(destination), i = 0;
	for (; i < len && source[i] != '\0'; i++) {
		destination[i + len_dest] = source[i];
	}
	destination[len_dest + i] = '\0';

	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	int i = 0, j = 0;
	for (; i < strlen(str1) && j < strlen(str2); i++, j++) {
		if (str1[i] < str2[j]) {
			return -1;
		} else if (str1[i] > str2[j]) {
			return 1;
		}
	}
	if (strlen(str1) < strlen(str2))
		return -1;
	else if (strlen(str1) > strlen(str2))
		return 1;
	return 0;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	int i = 0, j = 0;
	for (; i < strlen(str1) && j < strlen(str2) && i < len; i++, j++) {
		if (str1[i] < str2[j]) {
			return -1;
		} else if (str1[i] > str2[j]) {
			return 1;
		}
	}
	return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	for (; *str != '\0'; str++) {
		if (*str == c) {
			return str;
		}
	}
	return NULL;
}

char *strrchr(const char *str, int c)
{
	char *temp;
	temp = str + strlen(str) - 1;
	for (; temp != str; temp--) {
		if (*temp == c) {
			return temp;
		}
	}
	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	if (*needle == '\0')
		return haystack;
	if (strlen(needle) > strlen(haystack))
		return NULL;
	for (int i = 0; i < strlen(haystack) - strlen(needle) + 1; i++) {
		int check = 1;
		for (int j = 0; j < strlen(needle); j++) {
			if (haystack[i + j] != needle[j]) {
				check = 0;
				break;
			}
		}
		if (check == 1)
			return haystack + i;
	}
	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	int len_needle = strlen(needle), len_haystack = strlen(haystack);
	if (*needle == '\0')
		return haystack;
	if (len_needle > len_haystack)
		return NULL;
	for (int i = len_haystack - len_needle + 1; i > 0 ; i--) {
		int check = 1;
		for (int j = 0; j < strlen(needle); j++) {
			if (haystack[i + j] != needle[j]) {
				check = 0;
				break;
			}
		}
		if (check == 1)
			return haystack + i;
	}
	return NULL;
}

//1byte = 1char => le folosim

void *memcpy(void *destination, const void *source, size_t num)
{
	return strncpy(destination, source, num);
}

void *memmove(void *destination, const void *source, size_t num)
{
	return strncpy(destination, source, num);
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	return strncmp(ptr1, ptr2, num);
}

void *memset(void *source, int value, size_t num)
{
	char * str = source;
	for (int i = 0; i < num; i++) {
		str[i] = value;
	}
	return source;
}
