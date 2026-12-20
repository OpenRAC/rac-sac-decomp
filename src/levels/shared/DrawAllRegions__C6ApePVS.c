/* DrawAllRegions__C6ApePVS -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every region of the PVS in order.
 */

typedef struct ApePVSRegion {
    unsigned char regionID;         /* 0x00 */
    char pad_01[0x5F];
} ApePVSRegion;

typedef struct ApePVS {
    char pad_00[0x10];
    unsigned char regionCount;      /* 0x10 */
    char pad_11[0xF];
    ApePVSRegion regions[1];        /* 0x20 */
} ApePVS;

extern void Draw__C12ApePVSRegion(const ApePVSRegion *self);

void DrawAllRegions__C6ApePVS(const ApePVS *self)
{
    unsigned int i;

    for (i = 0; i < self->regionCount; i++)
        Draw__C12ApePVSRegion(&self->regions[i]);
}
