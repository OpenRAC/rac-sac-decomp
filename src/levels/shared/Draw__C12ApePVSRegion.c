/* Draw__C12ApePVSRegion -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the box of the region in the colour of its region set.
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

typedef struct ApeRGBA {
    unsigned char r, g, b, a;
} ApeRGBA;

extern const ApeRGBA _12ApeRGBAConst$RED;
extern const ApeRGBA _12ApeRGBAConst$GREEN;
extern const ApeRGBA _12ApeRGBAConst$BLUE;
extern const ApeRGBA _12ApeRGBAConst$ORANGE;
extern const ApeRGBA _12ApeRGBAConst$WHITE;
extern void Draw__C8ApeAABoxRC7ApeRGBAPC4AMtx(const ApeAABox *self, const ApeRGBA *color, const struct AMtx *mtx);

void Draw__C12ApePVSRegion(const ApePVSRegion *self)
{
    ApeRGBA color;

    if (self->regionSet == 1)
        color = _12ApeRGBAConst$RED;
    else if (self->regionSet == 2)
        color = _12ApeRGBAConst$GREEN;
    else if (self->regionSet == 3)
        color = _12ApeRGBAConst$BLUE;
    else if (self->regionSet == 4)
        color = _12ApeRGBAConst$ORANGE;
    else
        color = _12ApeRGBAConst$WHITE;
    Draw__C8ApeAABoxRC7ApeRGBAPC4AMtx(&self->box, &color, 0);
}
