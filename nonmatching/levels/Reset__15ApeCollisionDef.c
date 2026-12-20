/* Reset__15ApeCollisionDef -- 112 bytes. FE.REL 0x0B4420 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x50; 5 of 28 words differ.
 * The prologue and vector copy match. At the end, the compiler issues the
 * store to one state word first, whereas retail stores it last. This is
 * store scheduling.
 *
 * Resets a collision definition: clears its bounding box, copies the zero
 * four-float vector into its offset slot, and clears the state words and a
 * flag byte.
 *
 * Reopen with the clearing done through an inline base-class reset shared
 * with the sibling definition types (same retail bytes), keeping the
 * current state-word clear order, which already matches retail, while the
 * last state-word clear moves into the shared helper.
 */
typedef struct ApeCollisionDef {
    char pad_000[0x10];         /* 0x000 */
    char box[0x20];             /* 0x010 */
    float offset[4];            /* 0x030 */
    unsigned char flag40;       /* 0x040 */
    char pad_041[0x1F];         /* 0x041 */
    int field_60;               /* 0x060 */
    int field_64;               /* 0x064 */
    int field_68;               /* 0x068 */
    int field_6C;               /* 0x06C */
} ApeCollisionDef;

extern char _10AVec3Const$ZERO[];
extern float _10AVec4Const$ZERO[];
extern void Reset__8ApeAABoxRC5AVec3(void *box, const void *v);

void Reset__15ApeCollisionDef(ApeCollisionDef *self)
{
    float *dst = self->offset;
    float *src = _10AVec4Const$ZERO;

    Reset__8ApeAABoxRC5AVec3(self->box, _10AVec3Const$ZERO);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    self->field_6C = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->flag40 = 0;
    self->field_68 = 0;
}
