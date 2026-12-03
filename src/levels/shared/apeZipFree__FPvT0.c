/* Release an allocation made for the compression library. */

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void apeZipFree__FPvT0(void *context, void *allocation)
{
    _Free__6ApeMemPv10ApeMemPool(allocation, 0);
}
