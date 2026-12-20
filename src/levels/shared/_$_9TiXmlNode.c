/* _$_9TiXmlNode -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the vtable pointer to the base class and releases a deleting
 * destructor's object.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/_$_12AglMovieBase.c.
 */

struct Object {
    const void *vtable;         /* 0x00 */
};

extern char _vt$9TiXmlBase[];
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_9TiXmlNode(struct Object *self, int flags)
{
    self->vtable = _vt$9TiXmlBase;
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
