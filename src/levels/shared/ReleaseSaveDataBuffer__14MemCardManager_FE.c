/* ReleaseSaveDataBuffer__14MemCardManager -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the two save-data buffers held by the memory card manager and clears their pointers.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Free__19AglTextureImageAttr.c.
 */
struct MemCardManager {
    unsigned char reserved_0[0x6E4];
    void *save_buf_0;      /* 0x6E4 */
    void *save_buf_1;      /* 0x6E8 */
};

extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

void ReleaseSaveDataBuffer__14MemCardManager(struct MemCardManager *self)
{
    if (self->save_buf_0 != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->save_buf_0, 0);
        self->save_buf_0 = 0;
    }
    if (self->save_buf_1 != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->save_buf_1, 0);
        self->save_buf_1 = 0;
    }
}
