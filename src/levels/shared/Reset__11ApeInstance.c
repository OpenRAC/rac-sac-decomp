/* Reset__11ApeInstance -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the instance part of an object back to its defaults: white, visible to all lights, no light set,
 * no links.
 */

typedef struct ApeRGBA { unsigned char r, g, b, a; } ApeRGBA;

typedef struct ApeInstance {
    char pad_00[0x110];
    int field_110;                          /* 0x110 */
    int field_114;                          /* 0x114 */
    unsigned int field_118;                 /* 0x118 */
    int field_11C;                          /* 0x11C */
    int field_120;                          /* 0x120 */
    int field_124;                          /* 0x124 */
    int field_128;                          /* 0x128 */
    char pad_12C[4];
    union {
        ApeRGBA color;                      /* 0x130 */
        struct {
            unsigned long long color : 32;
            unsigned long long pad_20 : 8;
            unsigned long long pad_28 : 8;
            unsigned long long flag_30 : 1;
            unsigned long long flag_31 : 1;
            unsigned long long flag_32 : 1;
        } bits;
    } u;
    int field_138;                          /* 0x138 */
    int field_13C;                          /* 0x13C */
    int field_140;                          /* 0x140 */
    int field_144;                          /* 0x144 */
} ApeInstance;

extern ApeRGBA _12ApeRGBAConst$WHITE;

static __inline__ void CopyColour(ApeRGBA *dst, const ApeRGBA *src)
{
    dst->r = src->r;
    dst->g = src->g;
    dst->b = src->b;
    dst->a = src->a;
}

void Reset__11ApeInstance(ApeInstance *self)
{
    self->field_110 = 0;
    self->field_114 = 0;
    self->field_118 = 0xFFFFFFFF;
    self->field_11C = 0;
    self->field_120 = 0;
    self->field_124 = 0;
    self->field_128 = 0;
    self->u.bits.pad_20 = 0;
    self->u.bits.pad_28 = 0;
    self->u.bits.flag_30 = 0;
    self->u.bits.flag_31 = 1;
    self->u.bits.flag_32 = 0;
    CopyColour(&self->u.color, &_12ApeRGBAConst$WHITE);
    self->field_138 = 0;
    self->field_13C = 0;
    self->field_140 = 0;
    self->field_144 = 0;
}
