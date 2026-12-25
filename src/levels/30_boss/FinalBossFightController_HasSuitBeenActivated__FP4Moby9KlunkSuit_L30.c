/* FinalBossFightController_HasSuitBeenActivated__FP4Moby9KlunkSuit -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the fight has already reached the given suit.
 */

typedef struct SuitStatus {
    int timer; /* 0x00 */
    int state; /* 0x04 */
} SuitStatus;

typedef struct BossState {
    int activatedCount; /* 0x00 */
    int currentSuit; /* 0x04 */
    SuitStatus suits[3]; /* 0x08 */
    char pad_20[0x40];
    unsigned char klunkDefeated; /* 0x60 */
    unsigned char suitDefeated; /* 0x61 */
    unsigned char movieFinished; /* 0x62 */
    unsigned char moviePending; /* 0x63 */
} BossState;

typedef struct Moby {
    char pad_00[0x58];
    BossState *state; /* 0x58 */
} Moby;


int FinalBossFightController_HasSuitBeenActivated__FP4Moby9KlunkSuit(Moby *self, int suit)
{
    BossState *state = self->state;

    switch (suit) {
    case 0:
        return state->activatedCount > 0;
    case 1:
        return state->activatedCount >= 2;
    case 2:
        return state->activatedCount >= 3;
    default:
        return 0;
    }
}
