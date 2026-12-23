/* Reset__11ApePointDef -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a point definition: empty bounds and sphere, cleared state words.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Reset__11ApeLightDef.c.
 */

typedef unsigned int u32;
typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApePointDef {
    char pad_00[0x10];
    AVec3 bounds[2];                        /* 0x10 */
    float sphere[4];                        /* 0x30 */
    unsigned char b40;                      /* 0x40 */
    char pad_41[0x1F];
    u32 w60;                                /* 0x60 */
    u32 w64;                                /* 0x64 */
    u32 w68;                                /* 0x68 */
    u32 w6C;                                /* 0x6C */
} ApePointDef;

extern AVec3 _10AVec3Const$ZERO;
extern float _10AVec4Const$ZERO[];
extern void Reset__8ApeAABoxRC5AVec3(AVec3 *box, const AVec3 *point);

static __inline__ void CopyVec4(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void Reset__11ApePointDef(ApePointDef *self)
{
    Reset__8ApeAABoxRC5AVec3(self->bounds, &_10AVec3Const$ZERO);
    CopyVec4(self->sphere, _10AVec4Const$ZERO);
    self->w60 = 0;
    self->w64 = 0;
    self->b40 = 0;
    self->w68 = 0;
    self->w6C = 0;
}
