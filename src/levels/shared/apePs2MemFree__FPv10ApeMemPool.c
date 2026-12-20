/* apePs2MemFree__FPv10ApeMemPool -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees a block back to one of the two PS2 heaps and updates the free
 * region counters in the platform globals.
 */

struct PlatformGlobals {
    char pad_000[0x44C];
    int freeStart;      /* 0x44C */
    int freeSize;       /* 0x450 */
    int freeCount;      /* 0x454 */
};

extern struct PlatformGlobals gplatformGlobals;
extern char D_FE_00248250[];
extern char D_FE_002481C0[];
extern int apePs2GetMemBlockSize__FPv(void *ptr);
extern void Free__13ApePs2MemHeapPv(void *heap, void *ptr);

void apePs2MemFree__FPv10ApeMemPool(void *ptr, int pool)
{
    int size;

    if (ptr == 0) {
        return;
    }
    size = apePs2GetMemBlockSize__FPv(ptr);
    gplatformGlobals.freeStart -= size;
    gplatformGlobals.freeSize += size;
    gplatformGlobals.freeCount -= 1;
    if (pool == 3) {
        Free__13ApePs2MemHeapPv(D_FE_00248250, ptr);
    } else {
        Free__13ApePs2MemHeapPv(D_FE_002481C0, ptr);
    }
}
