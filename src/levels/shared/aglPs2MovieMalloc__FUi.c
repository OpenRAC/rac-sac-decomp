/* Try the movie pool before falling back to the default pool. */

extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(
    unsigned int alignment, unsigned int bytes, int pool, int useReserve);

void *aglPs2MovieMalloc__FUi(unsigned int bytes)
{
    void *allocation = apePs2MemMalloc__FUiUi10ApeMemPoolb(16, bytes, 3, 1);

    if (!allocation)
        allocation = apePs2MemMalloc__FUiUi10ApeMemPoolb(16, bytes, 0, 0);
    return allocation;
}
