/* _$_t10ApeTRefPtr1Z6ApeTag -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor of the tag reference pointer: releases the referenced tag when
 * one is held and frees the holder itself when the deleting flag is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_12ApePVSRegion.c.
 */
typedef struct ApeTRefPtrTag {
    void *ptr;                  /* 0x00 */
} ApeTRefPtrTag;

extern void Release__6ApeTag(void *tag);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_t10ApeTRefPtr1Z6ApeTag(ApeTRefPtrTag *self, int flags)
{
    if (self->ptr != 0) {
        Release__6ApeTag(self->ptr);
    }
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
