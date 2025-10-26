// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

void *malloc(size_t size)
{
	if (size == 0)
		return NULL;

	void *ptr = mmap(NULL, size, PROT_READ | PROT_WRITE,
					MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

	if (ptr == MAP_FAILED)
		return NULL;

	if (mem_list_add(ptr, size) < 0) {
		munmap(ptr, size);
		return NULL;
	}

	return ptr;
}

void *calloc(size_t nmemb, size_t size)
{
	if (nmemb == 0 || size == 0)
		return NULL;

	size_t total_size;
	if (__builtin_mul_overflow(nmemb, size, &total_size))
		return NULL;

	void *ptr = malloc(total_size);
	if (ptr == NULL)
		return NULL;

	memset(ptr, 0, total_size);
	return ptr;
}

void free(void *ptr)
{
	if (ptr == NULL)
		return;

	struct mem_list *item = mem_list_find(ptr);
	if (item == NULL)
		return;

	size_t size = item->len;
	mem_list_del(ptr);
	munmap(ptr, size);
}

void *realloc(void *ptr, size_t size)
{
	if (ptr == NULL)
		return malloc(size);

	if (size == 0) {
		free(ptr);
		return NULL;
	}

	struct mem_list *item = mem_list_find(ptr);
	if (item == NULL)
		return NULL;

	void *new_ptr = malloc(size);
	if (new_ptr == NULL)
		return NULL;


	memcpy(new_ptr, ptr, size < item->len ? size : item->len);
	free(ptr);

	return new_ptr;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	size_t total_size;
	if (__builtin_mul_overflow(nmemb, size, &total_size))
		return NULL;

	return realloc(ptr, total_size);
}
