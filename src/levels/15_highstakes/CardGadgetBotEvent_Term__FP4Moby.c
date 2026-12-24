/* CardGadgetBotEvent_Term__FP4Moby -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Cleans up the gadget bot card event: removes its bots and props, gives the
 * player and the camera back, ends the button sequence and starts the arena.
 */

typedef struct Moby Moby;

typedef struct GadgetBotParams {
    Moby *controller;               /* 0x00 */
} GadgetBotParams;

typedef struct GadgetBotVars {
    Moby *bots[4];                  /* 0x00 */
    Moby *missile;                  /* 0x10 */
    Moby *bomb;                     /* 0x14 */
    Moby *weight;                   /* 0x18 */
    float sexyBotHeight;            /* 0x1C */
} GadgetBotVars;

struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0xD];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    GadgetBotParams *params;        /* 0x54 */
    GadgetBotVars *vars;            /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
};

typedef struct State State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    int flags;                      /* 0x264 */
    char pad_268[0x84C];
    StateMachine machine;           /* 0xAB4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned char G_highStakes_SkipFowardToArena2;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern Moby *SexyBot_GetInstance__Fv(void);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetActiveCam__Fb(int on);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void Lvl05CardGameController_PrepForArena__Fv(void);
extern int Lvl05CardGameController_CanStartPart2__Fv(void);
extern void HighStakesGBArena_StartChallenge__FiP4MobyPFv_v(int wave, Moby *moby, void *callback);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsBusy(Moby *controller)
{
    Bool busy;

    busy.value = 0;
    if (controller->flags & 1)
        busy.value = controller->mode != 0 && controller->mode != 6;
    return busy;
}

static __inline__ void StopController(Moby *controller)
{
    if (IsBusy(controller).value)
        controller->mode = 5;
}

void CardGadgetBotEvent_Term__FP4Moby(Moby *self)
{
    GadgetBotVars *vars = self->vars;
    PLAYER *player = g_pActivePlayer;

    if (vars->bots[0])
        MOBY_DestroyMoby__FP4MobybN21(vars->bots[0], 1, 1, 1);
    if (vars->bots[1])
        MOBY_DestroyMoby__FP4MobybN21(vars->bots[1], 1, 1, 1);
    if (vars->bots[2])
        MOBY_DestroyMoby__FP4MobybN21(vars->bots[2], 1, 1, 1);
    if (vars->bots[3])
        MOBY_DestroyMoby__FP4MobybN21(vars->bots[3], 1, 1, 1);
    if (vars->missile)
        MOBY_DestroyMoby__FP4MobybN21(vars->missile, 1, 1, 1);
    if (vars->weight)
        MOBY_DestroyMoby__FP4MobybN21(vars->weight, 1, 1, 1);
    SexyBot_GetInstance__Fv()->height = vars->sexyBotHeight;
    SetActiveState__12StateMachineP5State(&player->machine, 0);
    CAMDRIVER_EnableControl__Fb(1);
    CAMDRIVER_SetActiveCam__Fb(1);
    player->flags |= 0x400;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    StopController(self->params->controller);
    Lvl05CardGameController_PrepForArena__Fv();
    if (!G_highStakes_SkipFowardToArena2)
        HighStakesGBArena_StartChallenge__FiP4MobyPFv_v(0, g_pActivePlayer->moby, Lvl05CardGameController_CanStartPart2__Fv);
    else
        HighStakesGBArena_StartChallenge__FiP4MobyPFv_v(99, g_pActivePlayer->moby, Lvl05CardGameController_CanStartPart2__Fv);
}
