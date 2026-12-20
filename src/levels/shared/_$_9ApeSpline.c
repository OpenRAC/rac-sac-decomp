/* _$_9ApeSpline -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the spline: installs the base virtual table, releases the owned
 * buffer when present and, when the deleting flag is set, frees the object.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_14AglIRenderList.c.
 */

struct ApeSpline {
    char pad_00[0x24];
    void *buf_24;                /* 0x24 */
    char pad_28[8];
    const void *vtable_30;       /* 0x30 */
};

extern unsigned char _vt$9ApeSpline[];
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_9ApeSpline(struct ApeSpline *self, int flags)
{
    self->vtable_30 = _vt$9ApeSpline;
    if (self->buf_24) {
        _Free__6ApeMemPv10ApeMemPool(self->buf_24, 0);
    }
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
