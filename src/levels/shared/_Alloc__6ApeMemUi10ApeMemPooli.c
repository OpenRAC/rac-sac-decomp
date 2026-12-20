/* _Alloc__6ApeMemUi10ApeMemPooli -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes sure the memory manager is initialised, then allocates the requested
 * size from the given pool with the given alignment (no reserve).
 *
 * Adapted from rac-sac-decomp src/levels/shared/Alloc__9AgxBufferUiUi.c.
 */
extern void Initialize__9ApeMemMgrv(void);
extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(
    unsigned int alignment, unsigned int bytes, int pool, int useReserve);

void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment)
{
    Initialize__9ApeMemMgrv();
    return apePs2MemMalloc__FUiUi10ApeMemPoolb(alignment, size, pool, 0);
}
