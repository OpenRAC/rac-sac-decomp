/* FinalBossFightController_IsSuitOutOfChamber__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the current suit whether it has left its chamber.
 * An unknown suit counts as being out.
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


extern int KlunkKingpin_IsOutOfChamber__FP4Moby(Moby *suit);
extern int RoboRatchet_IsOutOfChamber__FP4Moby(Moby *suit);
extern int Nefarious_IsOutOfChamber__FP4Moby(Moby *suit);

int FinalBossFightController_IsSuitOutOfChamber__FP4Moby(Moby *self)
{
    BossParams *params = self->params;
    int suit = self->state->currentSuit;

    if (suit == 0) {
        return KlunkKingpin_IsOutOfChamber__FP4Moby(params->kingpin);
    } else if (suit == 2) {
        return RoboRatchet_IsOutOfChamber__FP4Moby(params->roboRatchet);
    } else if (suit == 1) {
        return Nefarious_IsOutOfChamber__FP4Moby(params->nefarious);
    }
    return 1;
}
