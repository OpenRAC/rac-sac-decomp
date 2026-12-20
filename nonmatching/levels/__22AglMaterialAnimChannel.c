/* __22AglMaterialAnimChannel -- 112 bytes. FE.REL 0x06D400 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x34; 7 of 28 words differ.
 * Only the placement of the 0.5 float store differs. Retail stores the
 * higher of the two float fields early and the lower one late (after the
 * integer clears), while the attempt stores the lower one early and the
 * higher one after the flags word but before the integer clears. The
 * mismatch class is store scheduling.
 *
 * Constructor for a material animation channel. It rewrites the flags word
 * with masks and set bits, stores defaults of 1.0 and 0.5 into float
 * fields, clears the remaining state words, and returns this.
 *
 * Reopen with the two 0.5 assignments swapped or combined in one chained
 * assignment, so the early store lands on the other field, or when a
 * matched sibling constructor with the same float-default pattern is
 * available.
 */
typedef struct AglMaterialAnimChannel {
    int field_00;               /* 0x00 */
    int field_04;               /* 0x04 */
    float field_08;             /* 0x08 */
    int field_0C;               /* 0x0C */
    int field_10;               /* 0x10 */
    int field_14;               /* 0x14 */
    float field_18;             /* 0x18 */
    float field_1C;             /* 0x1C */
    int flags;                  /* 0x20 */
    int field_24;               /* 0x24 */
    int field_28;               /* 0x28 */
    int field_2C;               /* 0x2C */
} AglMaterialAnimChannel;

void *__22AglMaterialAnimChannel(void *self)
{
    AglMaterialAnimChannel *ch = (AglMaterialAnimChannel *)self;
    int flags;

    flags = ch->flags;
    flags &= -0x10;
    flags &= -0xFF1;
    flags |= 0x30;
    flags &= 0xFFF00FFF;
    flags |= 0x1000;
    ch->field_1C = 0.5f;
    ch->field_08 = 1.0f;
    ch->flags = flags;
    ch->field_00 = 0;
    ch->field_04 = 0;
    ch->field_0C = 0;
    ch->field_10 = 0;
    ch->field_14 = 0;
    ch->field_18 = 0.5f;
    ch->field_24 = 0;
    ch->field_28 = 0;
    ch->field_2C = 0;
    return self;
}
