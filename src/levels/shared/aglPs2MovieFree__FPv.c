/* aglPs2MovieFree__FPv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees a movie allocation with the pool that matches whether the pointer
 * lies in the volatile heap.
 */

extern void *apePs2MemGetVolatileHeap__Fv(void);
extern int QueryInHeap__13ApePs2MemHeapPv(void *heap, void *pointer);
extern void apePs2MemFree__FPv10ApeMemPool(void *data, int pool);

void aglPs2MovieFree__FPv(void *allocation)
{
    if (QueryInHeap__13ApePs2MemHeapPv(apePs2MemGetVolatileHeap__Fv(), allocation))
        apePs2MemFree__FPv10ApeMemPool(allocation, 3);
    else
        apePs2MemFree__FPv10ApeMemPool(allocation, 0);
}
