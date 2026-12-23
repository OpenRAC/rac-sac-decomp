/* __12ApePVSRegion -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: no region number, everything visible, an empty box and name.
 */

typedef unsigned int u32;
typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApeAABox {
    AVec3 min;                              /* 0x00 */
    AVec3 max;                              /* 0x10 */
} ApeAABox;

typedef struct ApePVSRegion {
    unsigned char regionID;                 /* 0x00 */
    unsigned char regionSet;                /* 0x01 */
    u32 visRegionsMask;                     /* 0x04 */
    ApeAABox box;                           /* 0x10 */
    char name[32];                          /* 0x30 */
    u32 nameHash;                           /* 0x50 */
    struct ApeLightSet *lightSet;           /* 0x54 */
} ApePVSRegion;

extern const AVec3 _10AVec3Const$ZERO;

static __inline__ void CopyVec3(AVec3 *dst, const AVec3 *src)
{
    *dst = *src;
}

ApePVSRegion *__12ApePVSRegion(ApePVSRegion *self)
{
    self->regionID = 0xFF;
    self->regionSet = 0;
    self->visRegionsMask = 0xFFFFFFFF;
    CopyVec3(&self->box.min, &_10AVec3Const$ZERO);
    CopyVec3(&self->box.max, &_10AVec3Const$ZERO);
    self->nameHash = 0;
    self->lightSet = 0;
    self->name[0] = 0;
    return self;
}
