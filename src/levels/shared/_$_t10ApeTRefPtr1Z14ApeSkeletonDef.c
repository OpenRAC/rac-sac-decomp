/* _$_t10ApeTRefPtr1Z14ApeSkeletonDef -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor of the skeleton-definition reference pointer: releases the referenced definition when
 * one is held and frees the holder itself when the deleting flag is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_12ApePVSRegion.c.
 */
typedef struct ApeTRefPtrSkel {
    void *ptr;                  /* 0x00 */
} ApeTRefPtrSkel;

extern void Release__14ApeSkeletonDef(void *def);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_t10ApeTRefPtr1Z14ApeSkeletonDef(ApeTRefPtrSkel *self, int flags)
{
    if (self->ptr != 0) {
        Release__14ApeSkeletonDef(self->ptr);
    }
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
