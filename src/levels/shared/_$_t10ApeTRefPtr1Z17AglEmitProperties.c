/* _$_t10ApeTRefPtr1Z17AglEmitProperties -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor of the emit-properties reference pointer: releases the referenced properties when
 * one is held and frees the holder itself when the deleting flag is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_12ApePVSRegion.c.
 */
typedef struct ApeTRefPtrEmit {
    void *ptr;                  /* 0x00 */
} ApeTRefPtrEmit;

extern void Release__17AglEmitProperties(void *props);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_t10ApeTRefPtr1Z17AglEmitProperties(ApeTRefPtrEmit *self, int flags)
{
    if (self->ptr != 0) {
        Release__17AglEmitProperties(self->ptr);
    }
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
