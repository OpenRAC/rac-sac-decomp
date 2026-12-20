/* _$_18ApeBucketAllocator -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the vtable pointer to the allocator base class and releases a
 * deleting destructor's object.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/_$_12AglMovieBase.c.
 */

struct Object {
    const void *vtable;         /* 0x00 */
};

extern char _vt$12ApeAllocator[];
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_18ApeBucketAllocator(struct Object *self, int flags)
{
    self->vtable = _vt$12ApeAllocator;
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
