/* _$_15AglRenderListUI -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the UI render list: installs the base render-list virtual table,
 * releases the owned list buffer and, when the deleting flag is set, frees
 * the object.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_Q23IFF7CReader.c.
 */

struct AglRenderListUI {
    void *items;                 /* 0x00 */
    char pad_04[0x30];           /* 0x04 */
    const void *vtable;          /* 0x34 */
};

extern unsigned char _vt$14AglIRenderList[];
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_15AglRenderListUI(struct AglRenderListUI *self, int flags)
{
    self->vtable = _vt$14AglIRenderList;
    if (self->items) {
        _Free__6ApeMemPv10ApeMemPool(self->items, 0);
        self->items = 0;
    }
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
