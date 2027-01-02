/* KudzuEye_UpdatePhase__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * In the third stage of the fight, advances the attack timer and moves on to the next of
 * the three attacks when the time of the current one is over.
 */

typedef struct KudzuEyeState {
    char pad_000[0x190];
    float attackTimer;                      /* 0x190 */
    unsigned int attack;                    /* 0x194 */
    char pad_198[0x10];
    unsigned char stage;                    /* 0x1A8 */
} KudzuEyeState;

typedef struct Moby {
    char pad_00[0x58];
    KudzuEyeState *state;                   /* 0x58 */
} Moby;

extern const float D_L23_00243A60[];              /* the length of each attack */

void KudzuEye_UpdatePhase__FP4Moby(Moby *self)
{
    KudzuEyeState *state = self->state;

    if (state->stage == 2) {
        state->attackTimer += 1.0f / 25.0f;
        if (state->attackTimer >= D_L23_00243A60[state->attack]) {
            state->attackTimer = 0.0f;
            state->attack++;
            if (state->attack >= 3)
                state->attack = 0;
        }
    }
}
