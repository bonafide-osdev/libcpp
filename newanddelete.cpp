extern "C" {
	void *malloc(unsigned int);
	void free(void *);
}

void* operator new(__SIZE_TYPE__ size)
{
	return malloc(size);
}

void* operator new[](__SIZE_TYPE__ size)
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
void operator delete(void *ptr, __SIZE_TYPE__)
{
	free(ptr);
}

void operator delete[](void *ptr, __SIZE_TYPE__)
{
	free(ptr);
}
