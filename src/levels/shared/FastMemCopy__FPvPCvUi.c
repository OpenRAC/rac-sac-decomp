/* Copy a count expressed in 32-bit words. */

extern void *memcpy(void *destination, const void *source, unsigned int bytes);

void *FastMemCopy__FPvPCvUi(void *destination, const void *source, unsigned int words)
{
    return memcpy(destination, source, words * 4);
}
