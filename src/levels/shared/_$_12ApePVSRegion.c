/* _$_12ApePVSRegion -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the region's light set and clears the pointer, then frees the
 * region itself when the deleting flag is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_Q23IFF7CReader.c.
 */

typedef struct ApePVSRegion {
    char pad_00[0x54];
    void *lightSet_54;  /* 0x54 */
} ApePVSRegion;

extern void Release__11ApeLightSet(void *lightSet);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_12ApePVSRegion(ApePVSRegion *self, int flags)
{
    if (self->lightSet_54 != 0) {
        Release__11ApeLightSet(self->lightSet_54);
        self->lightSet_54 = 0;
    }
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
