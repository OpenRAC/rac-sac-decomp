/* Reset__11ApePointDef -- 112 bytes. FE.REL 0x0B4CC8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x50; 4 of 28 words differ.
 * The box reset and vector copy match. The compiler places the flag byte
 * store at the start of the zeroing run, whereas retail does it near the
 * end, so those stores come out in a different order. This is store
 * scheduling.
 *
 * Resets a point definition: clears its bounding box, copies the zero
 * four-float vector into its vector field, and zeroes the scalar state
 * words and a flag byte.
 *
 * Reopen with the flag-byte clear placed after the third state-word clear
 * and before the last one, as retail sequences it; the attempt currently
 * clears it last and the compiler moved it to the front.
 */
struct ApeAABox;
struct AVec3;

extern void Reset__8ApeAABoxRC5AVec3(struct ApeAABox *box, const struct AVec3 *v);
extern unsigned char _10AVec3Const$ZERO[];
extern float _10AVec4Const$ZERO[];

struct ApePointDef {
    unsigned char pad_00[0x10];     /* 0x00 */
    unsigned char box[0x20];        /* 0x10 (ApeAABox, reset in place) */
    float vec[4];                   /* 0x30 */
    unsigned char pad_40[0x20];     /* 0x40 */
    int field60;                    /* 0x60 */
    int field64;                    /* 0x64 */
    int field68;                    /* 0x68 */
    int field6C;                    /* 0x6C */
};

void Reset__11ApePointDef(struct ApePointDef *self)
{
    float *dst;

    Reset__8ApeAABoxRC5AVec3((struct ApeAABox *)self->box,
                             (const struct AVec3 *)_10AVec3Const$ZERO);
    self->vec[0] = _10AVec4Const$ZERO[0];
    dst = self->vec;
    dst[1] = _10AVec4Const$ZERO[1];
    dst[2] = _10AVec4Const$ZERO[2];
    dst[3] = _10AVec4Const$ZERO[3];
    self->field6C = 0;
    self->field60 = 0;
    self->field64 = 0;
    self->field68 = 0;
    *(unsigned char *)self->pad_40 = 0;
}
