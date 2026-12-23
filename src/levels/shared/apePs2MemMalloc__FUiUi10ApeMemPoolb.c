/* apePs2MemMalloc__FUiUi10ApeMemPoolb -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a block from one of the two PS2 heaps and updates the counters in the
 * platform globals; a failure is printed unless it is allowed.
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
extern void *Alloc__13ApePs2MemHeapUiUi(void *heap, unsigned int alignment, unsigned int size);
extern int printf(const char *fmt, ...);

void *apePs2MemMalloc__FUiUi10ApeMemPoolb(unsigned int alignment, unsigned int size, int pool, int mayFail)
{
    void *ptr;

    if (pool == 3) {
        ptr = Alloc__13ApePs2MemHeapUiUi(D_FE_00248250, alignment, size);
    } else {
        ptr = Alloc__13ApePs2MemHeapUiUi(D_FE_002481C0, alignment, size);
    }
    if (ptr != 0) {
        gplatformGlobals.freeStart += apePs2GetMemBlockSize__FPv(ptr);
        gplatformGlobals.freeSize -= apePs2GetMemBlockSize__FPv(ptr);
        gplatformGlobals.freeCount += 1;
    } else if (!mayFail) {
        printf("\n\n****ERROR**** Failed to allocate:%d bytes\n\n", size);
    }
    return ptr;
}
