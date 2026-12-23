/* FindRegions__6ApePVSRC6ApeObj -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the mask of the visibility regions that contain the bounding box of an
 * object, one bit per region id.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct ApeAABox {
    u128 min;                       /* 0x00 */
    u128 max;                       /* 0x10 */
} ApeAABox;

typedef struct ApePVSRegion {
    unsigned char regionID;         /* 0x00 */
    char pad_01[0x5F];
} ApePVSRegion;

typedef struct ApePVS {
    char pad_00[0x10];
    unsigned char regionCount;      /* 0x10 */
    char pad_11[0x0F];
    ApePVSRegion regions[1];        /* 0x20 */
} ApePVS;

typedef struct ApeObj ApeObj;

extern const u128 _10AVec3Const$ZERO;

extern ApeAABox *CalcBBox__C6ApeObjR8ApeAABox(const ApeObj *self, ApeAABox *box);
extern int Contains__C12ApePVSRegionRC8ApeAABox(const ApePVSRegion *self, const ApeAABox *box);

static __inline__ void ApeAABox_Clear(ApeAABox *box)
{
    box->min = _10AVec3Const$ZERO;
    box->max = _10AVec3Const$ZERO;
}

unsigned int FindRegions__6ApePVSRC6ApeObj(ApePVS *self, const ApeObj *obj)
{
    ApeAABox box;
    const ApePVSRegion *region;
    unsigned int mask = 0;
    unsigned int i;

    ApeAABox_Clear(&box);
    CalcBBox__C6ApeObjR8ApeAABox(obj, &box);

    region = self->regions;
    for (i = 0; i < self->regionCount; i++, region++) {
        if (Contains__C12ApePVSRegionRC8ApeAABox(region, &box)) {
            mask |= 1 << region->regionID;
        }
    }
    return mask;
}
