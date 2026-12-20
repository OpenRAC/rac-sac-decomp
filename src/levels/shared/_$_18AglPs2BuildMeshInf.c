/* _$_18AglPs2BuildMeshInf -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the PS2 mesh build helper: releases its two temporary
 * buffers from the temp allocator when they are held, and frees the object
 * itself from the memory pool when the in-charge flag is set.
 */

extern void *GetTempAllocator__9ApeMemMgrv(void);
extern void Free__11ApeMemStackPv(void *stack, void *ptr);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, void *pool);

struct AglPs2BuildMeshInf {
    void *p00;                          /* 0x00 */
    char pad_04[0x08];                  /* 0x04 */
    void *p0C;                          /* 0x0C */
    unsigned char flag10;               /* 0x10 */
    char pad_11[0x23];                  /* 0x11 */
    int w34;                            /* 0x34 */
};

void _$_18AglPs2BuildMeshInf(struct AglPs2BuildMeshInf *self, int in_charge)
{
    if (self->flag10) {
        self->w34 = 0;
        if (self->p0C) {
            Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), self->p0C);
            self->p0C = 0;
        }
    }
    if (self->p00) {
        Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), self->p00);
        self->p00 = 0;
    }
    if (in_charge & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
