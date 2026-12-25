/* FinalBossFightController_NotifySuitDefeated__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the current suit as defeated, tells Klunk and clears the attacks still
 * in the arena.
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


extern void FinalBossFightController_SetSuitStatus__FP4Moby9SuitState(Moby *self, int state);
extern void FinalBossFightController_KillAllTransientAttacks__FP4Moby(Moby *self);
extern void Klunk_NotifySuitDefeated__FP4Moby(Moby *klunk);

void FinalBossFightController_NotifySuitDefeated__FP4Moby(Moby *self)
{
    BossState *state = self->state;
    BossParams *params = self->params;

    FinalBossFightController_SetSuitStatus__FP4Moby9SuitState(self, 2);
    Klunk_NotifySuitDefeated__FP4Moby(params->klunk);
    FinalBossFightController_KillAllTransientAttacks__FP4Moby(self);
    state->suitDefeated = 1;
}
