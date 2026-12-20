/* SetCameraPos__6ApePVSRC5AVec3 -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a camera position against every PVS region, ORs together the flags
 * of the regions that contain it and stores that mask (or -1 when no region
 * contains the camera). Returns 1 when at least one region contains it.
 */

struct AVec3;

typedef struct ApePVSRegion {
    unsigned char regionID;         /* 0x00 */
    char pad_01[0x3];
    unsigned int flags;             /* 0x04 */
    char pad_08[0x48];
    unsigned int key;               /* 0x50 */
    char pad_54[0xC];
} ApePVSRegion;

typedef struct ApePVS {
    char pad_00[0x10];
    unsigned char regionCount;      /* 0x10 */
    char pad_11[0x3];
    unsigned int cameraMask;        /* 0x14 */
    char pad_18[0x8];
    ApePVSRegion regions[1];        /* 0x20 */
} ApePVS;

extern int Contains__C12ApePVSRegionRC5AVec3(const ApePVSRegion *region, const struct AVec3 *object);

int SetCameraPos__6ApePVSRC5AVec3(ApePVS *self, const struct AVec3 *object)
{
    ApePVSRegion *region;
    unsigned int mask;
    unsigned int i;
    int found;

    found = 0;
    mask = 0;
    region = self->regions;
    for (i = 0; i < self->regionCount; i++, region++) {
        if (Contains__C12ApePVSRegionRC5AVec3(region, object)) {
            found = 1;
            mask |= region->flags;
        }
    }
    if (!found) {
        mask = 0xFFFFFFFF;
    }
    self->cameraMask = mask;
    return found;
}
