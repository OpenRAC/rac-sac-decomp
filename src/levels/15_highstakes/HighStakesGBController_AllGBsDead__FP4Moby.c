/* HighStakesGBController_AllGBsDead__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player's gadget bot and every gadget bot of the current arena
 * are dead.
 */

typedef struct Moby Moby;

typedef struct ControllerParams {
    char pad_00[0x5C];
    Moby *playerBot;               /* 0x5C */
} ControllerParams;

typedef struct ControllerState {
    int arenaIndex;                /* 0x00 */
    char pad_04[0x10];
    Moby *bots[3];                 /* 0x14 */
} ControllerState;

struct Moby {
    char pad_00[0x54];
    ControllerParams *params;      /* 0x54 */
    ControllerState *state;        /* 0x58 */
};

extern unsigned int D_L15_00298678[];
extern int GadgetBot_IsDead__FP4Moby(Moby *moby);

static __inline__ int IsBotDead(Moby *bot)
{
    return GadgetBot_IsDead__FP4Moby(bot) != 0;
}

int HighStakesGBController_AllGBsDead__FP4Moby(Moby *self)
{
    ControllerState *state = self->state;
    ControllerParams *params = self->params;
    unsigned int i;
    int dead;

    dead = IsBotDead(params->playerBot);
    for (i = 0; i < D_L15_00298678[state->arenaIndex]; i++) {
        dead &= IsBotDead(state->bots[i]);
    }
    return dead;
}
