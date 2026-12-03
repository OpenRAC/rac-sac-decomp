/* Release storage from the zlib callback. */

extern void free(void *allocation);

void zcfree(void *context, void *allocation)
{
    free(allocation);
}
