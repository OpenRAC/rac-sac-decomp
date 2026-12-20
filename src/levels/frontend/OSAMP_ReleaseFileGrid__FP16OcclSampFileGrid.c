/* OSAMP_ReleaseFileGrid__FP16OcclSampFileGrid -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the three buffers held by an occlusion sample file grid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ReleaseSaveDataBuffer__14MemCardManager_FE.c.
 */

struct OcclSampFileGrid {
    void *buf_0;    /* 0x00 */
    void *buf_1;    /* 0x04 */
    void *buf_2;    /* 0x08 */
};

extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

void OSAMP_ReleaseFileGrid__FP16OcclSampFileGrid(struct OcclSampFileGrid *grid)
{
    if (grid->buf_0 != 0) {
        _Free__6ApeMemPv10ApeMemPool(grid->buf_0, 0);
    }
    if (grid->buf_1 != 0) {
        _Free__6ApeMemPv10ApeMemPool(grid->buf_1, 0);
    }
    if (grid->buf_2 != 0) {
        _Free__6ApeMemPv10ApeMemPool(grid->buf_2, 0);
    }
}
