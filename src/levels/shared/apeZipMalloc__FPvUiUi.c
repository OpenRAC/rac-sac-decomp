/* Allocate the requested array for the compression library. */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void *apeZipMalloc__FPvUiUi(void *context, unsigned int count, unsigned int size)
{
    return _Alloc__6ApeMemUi10ApeMemPooli(count * size, 0, 16);
}
