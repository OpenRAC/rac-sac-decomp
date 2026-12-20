/* FindRegion__6ApePVSUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first region of the PVS whose key equals the given value, or
 * null when no region has it.
 */

typedef struct ApePVSRegion {
    unsigned char regionID;         /* 0x00 */
    char pad_01[0x4F];
    unsigned int key;               /* 0x50 */
    char pad_54[0xC];
} ApePVSRegion;

typedef struct ApePVS {
    char pad_00[0x10];
    unsigned char regionCount;      /* 0x10 */
    char pad_11[0xF];
    ApePVSRegion regions[1];        /* 0x20 */
} ApePVS;

ApePVSRegion *FindRegion__6ApePVSUi(ApePVS *self, unsigned int key)
{
    ApePVSRegion *region = self->regions;
    unsigned int i;

    for (i = 0; i < self->regionCount; i++, region++) {
        if (region->key == key)
            return region;
    }
    return 0;
}
