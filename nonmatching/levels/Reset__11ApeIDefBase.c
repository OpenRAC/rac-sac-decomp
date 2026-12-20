/* Reset__11ApeIDefBase -- 112 bytes. FE.REL 0x0EC128 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x50; 5 of 28 words differ.
 * The box reset and vector copy match. The compiler emits the zero stores
 * in a different order from retail, so a run of stores to the scalar fields
 * is permuted. This is store ordering (scheduling).
 *
 * Resets a definition base object: clears its bounding box, copies the zero
 * four-float vector into its vector field, and zeroes the scalar state
 * words and a flag byte.
 *
 * Reopen with the flag byte written as a named byte member at the 0x40 slot
 * instead of through a cast of the padding array, keeping the current clear
 * order (state words, then the flag byte, then the last state word), since
 * that order already matches retail and the compiler moved only the final
 * state store to the front.
 */
struct ApeAABox;
struct AVec3;

extern void Reset__8ApeAABoxRC5AVec3(struct ApeAABox *box, const struct AVec3 *v);
extern unsigned char _10AVec3Const$ZERO[];
extern float _10AVec4Const$ZERO[];

struct ApeIDefBase {
    unsigned char pad_00[0x10];     /* 0x00 */
    unsigned char box[0x20];        /* 0x10 (ApeAABox, reset in place) */
    float vec[4];                   /* 0x30 */
    unsigned char pad_40[0x20];     /* 0x40 */
    int field60;                    /* 0x60 */
    int field64;                    /* 0x64 */
    int field68;                    /* 0x68 */
    int field6C;                    /* 0x6C */
};

void Reset__11ApeIDefBase(struct ApeIDefBase *self)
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
    *(unsigned char *)self->pad_40 = 0;
    self->field68 = 0;
}
