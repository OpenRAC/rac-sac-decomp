/* Allocate storage for the zlib callback. */

extern void *malloc(unsigned int bytes);

void *zcalloc(void *context, unsigned int count, unsigned int width)
{
    return malloc(count * width);
}
