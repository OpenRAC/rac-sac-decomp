/* _$_17LOADER_TextureSet -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Deleting-destructor body for a texture set: resets the virtual table
 * and, when the delete flag is set, releases the object to the pool.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_12AglMovieBase.c.
 */

struct LOADER_TextureSet {
    char pad_00[0x24];
    const void *vtable;     /* 0x24 */
};

extern char _vt$17LOADER_TextureSet[];
extern void BucketFree__6ApeMemPvUi(void *object, unsigned int size);

void _$_17LOADER_TextureSet(struct LOADER_TextureSet *self, int flags)
{
    self->vtable = _vt$17LOADER_TextureSet;
    if (flags & 1)
        BucketFree__6ApeMemPvUi(self, 0x28);
}
