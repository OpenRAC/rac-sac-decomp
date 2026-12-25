/* FinalBossFightController_PrepareCurrentSuitForActivation__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the current suit whether it is the one being activated.
 */

typedef struct BossParams {
    char pad_00[0x4];
    struct Moby *klunk; /* 0x04 */
    struct Moby *kingpin; /* 0x08 */
    struct Moby *roboRatchet; /* 0x0C */
    struct Moby *nefarious; /* 0x10 */
    struct Moby *arena; /* 0x14 */
} BossParams;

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
    char pad_00[0x54];
    BossParams *params; /* 0x54 */
    BossState *state; /* 0x58 */
} Moby;


extern void KlunkKingpin_SetSuitActivating__FP4Mobyb(Moby *suit, int activating);
extern void RoboRatchet_SetSuitActivating__FP4Mobyb(Moby *suit, int activating);
extern void Nefarious_SetSuitActivating__FP4Mobyb(Moby *suit, int activating);

void FinalBossFightController_PrepareCurrentSuitForActivation__FP4Moby(Moby *self)
{
    BossState *state = self->state;
    BossParams *params = self->params;
    int activating = state->suits[state->currentSuit].state == 3;

    switch (state->currentSuit) {
    case 0:
        KlunkKingpin_SetSuitActivating__FP4Mobyb(params->kingpin, activating);
        break;
    case 2:
        RoboRatchet_SetSuitActivating__FP4Mobyb(params->roboRatchet, activating);
        break;
    case 1:
        Nefarious_SetSuitActivating__FP4Mobyb(params->nefarious, activating);
        break;
    }
}
