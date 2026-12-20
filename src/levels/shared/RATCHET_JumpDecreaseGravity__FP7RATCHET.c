/* RATCHET_JumpDecreaseGravity__FP7RATCHET -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Jump gravity helper: while the jump state is active, ticks the value
 * timer down and grows the fall timer, or resets the value when the
 * jump flags do not allow the reduced gravity.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_04AB20.c.
 */

typedef struct RatchetJumpBlock {
    char pad_00[0x14];
    unsigned int flags_14;      /* 0x14 (RATCHET + 0x94) */
} RatchetJumpBlock;

typedef struct RATCHET {
    char pad_00[0x80];
    RatchetJumpBlock jump_80;   /* 0x80 */
    char pad_98[0xAE4 - 0x98];
    float timer_AE4;            /* 0xAE4 */
    float value_AE8;            /* 0xAE8 */
    char pad_AEC[0xB08 - 0xAEC];
    int state_B08;              /* 0xB08 */
} RATCHET;

extern char *pGV;

void RATCHET_JumpDecreaseGravity__FP7RATCHET(RATCHET *self)
{
    RatchetJumpBlock *jump;
    float value;
    float timer;

    jump = &self->jump_80;
    if (self->state_B08 != 1) {
        return;
    }
    if ((jump->flags_14 & 0x80) || (*(unsigned short *)(pGV + 0x42) != 0 && (jump->flags_14 & 0x100))) {
        value = self->value_AE8 - 1.0f;
        self->value_AE8 = value;
        if (value > 0.0f) {
            return;
        }
        timer = self->timer_AE4 + 0.002f;
        self->timer_AE4 = timer;
        if (0.007f < timer) {
            self->timer_AE4 = 0.007f;
        }
        return;
    }
    self->value_AE8 = 10000.0f;
}
