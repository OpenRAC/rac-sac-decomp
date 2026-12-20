/* _$_20AglPostProcContainer -- 128 bytes. FE.REL 0x0E4AB8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x48; 5 of 32 words differ.
 * All calls and the free test match, but the vtable store to one particular
 * member is emitted first in the attempt, whereas retail emits it last, in
 * the delay slot of the branch. The four other stores shift by one position
 * accordingly. Store scheduling class.
 *
 * Destructor of the post-process container. It resets the vtable pointers,
 * destroys the embedded screen-warp and mask members, and frees the object
 * when the delete bit of the in-charge argument is set.
 *
 * Reopen with the member stores expressed through a typed struct with named
 * vtable fields, which may let the compiler order and fill the delay slot
 * as retail does; sibling destructors with the same shape would help
 * confirm the layout.
 */
extern char _vt$24AglPostProcContainerBase[];
extern char _vt$12AglIPostProc[];
extern void _$_25AglPostProcScreenWarpBase(void *self, int in_charge);
extern void _$_19AglPostProcMaskBase(void *self, int in_charge);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, void *pool);

void _$_20AglPostProcContainer(void *self, int in_charge)
{
    *(void **)((char *)self + 0x17D4) = (void *)_vt$24AglPostProcContainerBase;
    _$_25AglPostProcScreenWarpBase((char *)self + 0x144, 2);
    _$_19AglPostProcMaskBase((char *)self + 0x10C, 2);
    *(void **)((char *)self + 0x30) = (void *)_vt$12AglIPostProc;
    *(void **)((char *)self + 0xFC) = (void *)_vt$12AglIPostProc;
    *(void **)((char *)self + 0xE0) = (void *)_vt$12AglIPostProc;
    *(void **)((char *)self + 0xA0) = (void *)_vt$12AglIPostProc;
    *(void **)((char *)self + 0x70) = (void *)_vt$12AglIPostProc;
    if (in_charge & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
