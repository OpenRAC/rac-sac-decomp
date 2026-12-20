/* _$_19AglPostProcMaskBase -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the post-process mask: installs the mask vtable, resets the
 * mask, destroys the embedded array, switches to the base post-process vtable
 * and frees the object when the deleting flag is set.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/_$_t12ApeTFreeList1Z10AglTexture.c.
 */

typedef struct AglPostProcMaskBase {
    char pad_00[0x10];          /* 0x00 */
    void *vptr;                 /* 0x10 */
    char array[0x04];           /* 0x14 */
} AglPostProcMaskBase;

extern char _vt$19AglPostProcMaskBase[];
extern char _vt$12AglIPostProc[];
extern void Reset__19AglPostProcMaskBase(AglPostProcMaskBase *self);
extern void Destroy__12ApeArrayBase(void *array);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_19AglPostProcMaskBase(AglPostProcMaskBase *self, int in_charge)
{
    self->vptr = _vt$19AglPostProcMaskBase;
    Reset__19AglPostProcMaskBase(self);
    Destroy__12ApeArrayBase(self->array);
    self->vptr = _vt$12AglIPostProc;
    if (in_charge & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
