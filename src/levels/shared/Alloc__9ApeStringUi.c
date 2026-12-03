/* Allocate aligned storage for a string. */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

char *Alloc__9ApeStringUi(unsigned int bytes)
{
    return _Alloc__6ApeMemUi10ApeMemPooli(bytes, 0, 16);
}
