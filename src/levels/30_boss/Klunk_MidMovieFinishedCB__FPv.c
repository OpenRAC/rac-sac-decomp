/* Klunk_MidMovieFinishedCB__FPv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs when the movie in the middle of the fight ends: clears the attacks, switches
 * the current suit off unless its type is 0x8FC03FBE, and turns the help texts on again.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct KlunkParams KlunkParams;
typedef struct KlunkState KlunkState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    KlunkParams *params;            /* 0x54 */
    KlunkState *state;              /* 0x58 */
} Moby;

struct KlunkParams {
    char pad_00[0x38];
    Moby *fightController;          /* 0x38 */
};

struct KlunkState {
    char pad_00[0xA4];
    unsigned char midMovieDone;     /* 0xA4 */
};

extern void FinalBossFightController_KillAllTransientAttacks__FP4Moby(Moby *self);
extern Moby *FinalBossFightController_GetCurrentSuit__FP4Moby(Moby *self);
extern void FinalBossFightController_NotifySuitDeactivating__FP4Moby(Moby *self);
extern void HUDHELP_Enable__Fb(int enable);

void Klunk_MidMovieFinishedCB__FPv(void *arg)
{
    Moby *self = arg;
    KlunkParams *params = self->params;
    KlunkState *state = self->state;

    FinalBossFightController_KillAllTransientAttacks__FP4Moby(params->fightController);
    if (FinalBossFightController_GetCurrentSuit__FP4Moby(params->fightController)->type->id != 0x8FC03FBE)
        FinalBossFightController_NotifySuitDeactivating__FP4Moby(params->fightController);
    state->midMovieDone = 1;
    HUDHELP_Enable__Fb(1);
}
