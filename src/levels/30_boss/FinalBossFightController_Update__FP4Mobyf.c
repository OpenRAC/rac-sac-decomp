/* FinalBossFightController_Update__FP4Mobyf -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the fight: once Klunk is defeated, plays the final movie and updates the
 * victory; before that, counts down the repair time of the suits.
 * The movie object returned by the movie request is not used.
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


struct AglMovie;

extern void PLAYER_SetInvulnerbilityTimer__Ff(float time);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern void FinalBossFightController_MovieFinishedCB__FPv(void *arg);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int flag, void (*finished)(void *), void *arg, int value, int flag2);
extern void FinalBossFightController_UpdateWon__FP4Moby(Moby *self);
extern void KlunkKingpin_NotifyRepairComplete__FP4Moby(Moby *suit);
extern void RoboRatchet_NotifyRepairComplete__FP4Moby(Moby *suit);
extern void Nefarious_NotifyRepairComplete__FP4Moby(Moby *suit);

static __inline__ void NotifyRepairComplete(Moby *self, int suit)
{
    BossParams *params = self->params;

    switch (suit) {
    case 0:
        KlunkKingpin_NotifyRepairComplete__FP4Moby(params->kingpin);
        break;
    case 2:
        RoboRatchet_NotifyRepairComplete__FP4Moby(params->roboRatchet);
        break;
    case 1:
        Nefarious_NotifyRepairComplete__FP4Moby(params->nefarious);
        break;
    }
}

void FinalBossFightController_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    BossState *state = self->state;
    int i;

    if (state->klunkDefeated) {
        PLAYER_SetInvulnerbilityTimer__Ff(100.0f);
        if (state->moviePending) {
            if (LevelMusic_IsVOPlayingOrQueued__Fv()) {
                return;
            }
            VID_MovieRequest__FUibPFPv_vPviT1(3, 1, FinalBossFightController_MovieFinishedCB__FPv, self, 0, 1);
            state->moviePending = 0;
        }
        FinalBossFightController_UpdateWon__FP4Moby(self);
        return;
    }
    for (i = 0; i < 3; i++) {
        SuitStatus *status = &state->suits[i];

        if (status->state == 1 || status->state == 2) {
            status->timer--;
            if (status->timer <= 0) {
                status->state = 0;
                NotifyRepairComplete(self, i);
            }
        }
    }
}
