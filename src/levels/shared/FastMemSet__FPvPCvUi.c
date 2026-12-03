/* Fill a count expressed in 32-bit words with the supplied byte. */

extern void *memset(void *destination, int value, unsigned int bytes);

void *FastMemSet__FPvPCvUi(void *destination, const void *source, unsigned int words)
{
    return memset(destination, *(const unsigned char *)source, words * 4);
}
