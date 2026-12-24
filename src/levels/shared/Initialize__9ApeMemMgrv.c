/* Initialize__9ApeMemMgrv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the one-time memory system setup: marks the manager initialized,
 * runs the pre-memory-system setup, and builds the memory stack from a
 * fresh allocation. Returns 1 in both the first and repeated calls.
 */

struct ApeMemMgr {
    unsigned char initialized;      /* 0x00 */
    char pad_01[0x3];
    void *stack;                    /* 0x04 */
};

extern struct ApeMemMgr D_FE_00248048;
extern void apePs2PreMemorySystemInitialize__Fv(void);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void *__11ApeMemStackUi10ApeMemPool(void *block, unsigned int size, int pool);

int Initialize__9ApeMemMgrv(void)
{
    if (D_FE_00248048.initialized != 0) {
        return 1;
    }
    D_FE_00248048.initialized = 1;
    apePs2PreMemorySystemInitialize__Fv();
    D_FE_00248048.stack = __11ApeMemStackUi10ApeMemPool(
        _Alloc__6ApeMemUi10ApeMemPooli(0x14, 0, 0x10), 0x41000, 3);
    return 1;
}
