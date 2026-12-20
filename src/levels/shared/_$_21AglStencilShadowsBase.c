/* _$_21AglStencilShadowsBase -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Base destructor: installs the base vtable, releases the two pool
 * allocations and the buffer, and frees the object itself when the
 * in-charge flag bit is set.
 */

struct AglStencilShadowsBase {
    void *alloc00;              /* 0x00 */
    char pad_04[0x4];           /* 0x04 */
    char buffer08[0x28];        /* 0x08 AgxBuffer, freed in place */
    void *alloc30;              /* 0x30 */
    char pad_34[0x14];          /* 0x34 */
    void *vtable48;             /* 0x48 */
};

extern char _vt$21AglStencilShadowsBase[];
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);
extern void Free__9AgxBuffer(void *buffer);

void _$_21AglStencilShadowsBase(struct AglStencilShadowsBase *self, int inCharge)
{
    self->vtable48 = _vt$21AglStencilShadowsBase;
    _Free__6ApeMemPv10ApeMemPool(self->alloc00, 0);
    _Free__6ApeMemPv10ApeMemPool(self->alloc30, 0);
    Free__9AgxBuffer(self->buffer08);
    if (inCharge & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
