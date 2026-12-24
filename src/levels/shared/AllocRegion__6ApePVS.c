/* AllocRegion__6ApePVS -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands out the next free region of the table and counts it.
 * The index is a separate copy of the count, which the retail code makes too.
 */

typedef struct ApePVSRegion {
    unsigned char regionID;     /* 0x00 */
    char pad_01[0x5F];
} ApePVSRegion;

typedef struct ApePVS {
    char pad_00[0x10];
    unsigned char regionCount;  /* 0x10 */
    char pad_11[0xF];
    ApePVSRegion regions[1];    /* 0x20 */
} ApePVS;

ApePVSRegion *AllocRegion__6ApePVS(ApePVS *self)
{
    int count = self->regionCount;
    int index = count++;

    self->regionCount = count;
    return &self->regions[index];
}
