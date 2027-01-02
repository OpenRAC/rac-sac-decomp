/* FinalBossFightController_SetSuitStatus__FP4Moby9SuitState -- 212 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Changes the state of the current suit, switches the suit off when it is
 * deactivating or defeated, and starts the repair time of that state.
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


extern void KlunkKingpin_SetSuitActive__FP4Mobyb(Moby *suit, int active);
extern void RoboRatchet_SetSuitActive__FP4Mobyb(Moby *suit, int active);
extern void Nefarious_SetSuitActive__FP4Mobyb(Moby *suit, int active);

void FinalBossFightController_SetSuitStatus__FP4Moby9SuitState(Moby *self, int newState)
{
    BossParams *params = self->params;
    BossState *state = self->state;
    SuitStatus *status = &state->suits[state->currentSuit];

    status->state = newState;
    if (newState == 1 || newState == 2) {
        switch (state->currentSuit) {
        case 0:
            KlunkKingpin_SetSuitActive__FP4Mobyb(params->kingpin, 0);
            break;
        case 2:
            RoboRatchet_SetSuitActive__FP4Mobyb(params->roboRatchet, 0);
            break;
        case 1:
            Nefarious_SetSuitActive__FP4Mobyb(params->nefarious, 0);
            break;
        }
    }
    if (status->state == 1) {
        status->timer = 125;
    } else if (status->state == 2) {
        status->timer = 375;
    } else {
        status->timer = 0;
    }
}
