#include "types.h"
#include "stdlib.h"

void* operator new(size_t size)
{
	return malloc(size);
}

void* operator new[](size_t size)
{
	return malloc(size);
}

void operator delete(void *ptr)
{
	free(ptr);
}

void operator delete[](void *ptr)
{
	free(ptr);
}

// The sized forms C++14 compilers call when they know the size
void operator delete(void *ptr, size_t)
{
	free(ptr);
}

void operator delete[](void *ptr, size_t)
{
	free(ptr);
}
