/* Release__14ApeSkeletonDef -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops one reference and destroys the definition when none remain.
 */

struct ApeSkeletonDef {
    short refCount;             /* 0x0 */
};

extern void _$_14ApeSkeletonDef(struct ApeSkeletonDef *self, int flags);

static __inline__ void SafeDelete(struct ApeSkeletonDef **object)
{
    struct ApeSkeletonDef *def = *object;

    if (def) {
        _$_14ApeSkeletonDef(def, 3);
        *object = 0;
    }
}

void Release__14ApeSkeletonDef(struct ApeSkeletonDef *self)
{
    if (--self->refCount <= 0)
        SafeDelete(&self);
}
