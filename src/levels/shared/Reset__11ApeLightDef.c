/* Reset__11ApeLightDef -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a light definition to its defaults: clears the bounds, sets the
 * position and direction vectors, sets the unit scale, and zeroes the
 * remaining state words.
 */

typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApeLightDef {
    unsigned char pad_00[0x10];
    unsigned char bounds[0x20];     /* 0x10: ApeAABox */
    float vec4_30[4];               /* 0x30 */
    unsigned char b40;              /* 0x40 */
    unsigned char pad_41[0x1F];     /* 0x41 */
    unsigned int w60;               /* 0x60 */
    unsigned int w64;               /* 0x64 */
    unsigned int w68;               /* 0x68 */
    unsigned int w6C;               /* 0x6C */
    unsigned int w70;               /* 0x70 */
    unsigned char pad_74[0xC];      /* 0x74 */
    AVec3 vec3_80;                  /* 0x80 */
    float scale90;                  /* 0x90 */
    unsigned int w94;               /* 0x94 */
    unsigned int w98;               /* 0x98 */
    unsigned int w9C;               /* 0x9C */
} ApeLightDef;

extern AVec3 _10AVec3Const$ZERO;
extern AVec3 _10AVec3Const$ONE;
extern float _10AVec4Const$ZERO[];
extern void Reset__8ApeAABoxRC5AVec3(void *box, const AVec3 *v);

void Reset__11ApeLightDef(ApeLightDef *self)
{
    float *dst;
    const float *src;

    Reset__8ApeAABoxRC5AVec3(self->bounds, &_10AVec3Const$ZERO);
    dst = self->vec4_30;
    src = _10AVec4Const$ZERO;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    self->w60 = 0;
    self->w64 = 0;
    self->b40 = 0;
    self->w68 = 0;
    self->w6C = 0;
    self->w70 = 0;
    self->vec3_80 = _10AVec3Const$ONE;
    self->scale90 = 1.0f;
    self->w94 = 0;
    self->w98 = 0;
    self->w9C = 0;
}
