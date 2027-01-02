/* HighStakesGBController_Update__FP4Mobyf -- 1916 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the gadget bot arena challenge: starts an arena, sends its waves of
 * enemies through free entrances, and handles victory, defeat and leaving.
 * As in the original code, a failed spawn advances the enemy index in a branch of
 * its own, with the same statement as the end of the loop, and mode 0 has an
 * empty case.
 */

typedef struct Moby Moby;

typedef struct State State;

typedef struct StateMachine {
    State *current;                /* 0x0 */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0xAB4];
    StateMachine states;           /* 0xAB4 */
    char pad_AB8[0x200];
    int stateIdle;                 /* 0xCB8 */
} PLAYER;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;               /* 0x30 */
} MobyType;

/* An enemy slot of the wave object. */
typedef struct EnemySlot {
    Moby *moby;                    /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;          /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct ArenaParams {
    char pad_00[0x10];
    Moby *hazard;                  /* 0x10 */
    char pad_14[4];
    Moby *spawners[0];             /* 0x18, one for each enemy of the wave */
} ArenaParams;

typedef struct SpawnerParams {
    char pad_00[0x40];
    unsigned char hasEntrance;     /* 0x40 */
    char pad_41[3];
    Moby *entrance;                /* 0x44 */
    struct MATRIX4 *camera;        /* 0x48 */
} SpawnerParams;

typedef struct ControllerParams {
    Moby *arenas[8];               /* 0x00 */
    Moby *triggers[8];             /* 0x20 */
    Moby *entrances[6];            /* 0x40 */
    Moby *wave;                    /* 0x58 */
    Moby *playerBot;               /* 0x5C */
    char pad_60[0xC];
    Moby *clank;                   /* 0x6C */
} ControllerParams;

typedef struct ControllerState {
    int arenaIndex;                /* 0x00 */
    Moby *arena;                   /* 0x04 */
    unsigned int enemyIndex;       /* 0x08 */
    void (*onExit)(void);          /* 0x0C */
    Moby *playerMoby;              /* 0x10 */
    Moby *bots[3];                 /* 0x14 */
    int field_20;                  /* 0x20 */
} ControllerState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                /* 0x40 */
    unsigned char form;            /* 0x44 */
    unsigned char mode;            /* 0x45 */
    unsigned char phase;           /* 0x46 */
    char pad_47[0xD];
    void *params;                  /* 0x54 */
    void *state;                   /* 0x58 */
    char pad_5C[0x14];
    float timer;                   /* 0x70 */
};

extern unsigned char G_highStakes_SkipCurrentArenaChallenge;
extern unsigned char G_highStakes_SkipFowardToArena1;
extern unsigned char G_highStakes_SkipFowardToArena2;
extern int D_L15_00259870;
extern unsigned int D_L15_00298678[];

extern int rand(void);
extern void HighStakesGB_UpdateEntryCam__Fv(void);
extern void HighStakesGBWaveHazard_Activate__FP4Moby(Moby *hazard);
extern void HighStakesGBWaveHazard_Deactivate__FP4Moby(Moby *hazard);
extern void ArenaFailureTrigger_StartChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void PLAYER_Activate__FP6PLAYER(PLAYER *player);
extern void HighStakesGBClank_SetHP__FP4Mobyf(Moby *clank, float health);
extern void HighStakesGBClank_EnterArena__FP4Moby(Moby *clank);
extern void HighStakesGBClank_ExitArena__FP4Moby(Moby *clank);
extern int HighStakesGBClank_IsDead__FP4Moby(Moby *clank);
extern int ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(Moby *arena, unsigned int index, Moby *wave, Moby *entrance, void *extra);
extern unsigned int ArenaWave_GetEnemyWaveCount__FP4Moby(Moby *arena);
extern void HighStakesGB_EntryCamOnce__FP7MATRIX4f(struct MATRIX4 *camera, float time);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern Moby *GBArena_UpdateWait__FP4MobyN20b(Moby *controller, Moby *arena, Moby *wave, int a);
extern void GadgetBot_StartCelebrate__FP4Moby(Moby *bot);
extern int HighStakesGBController_AllGBsDead__FP4Moby(Moby *controller);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int buttons, char *title, char *text, char *extra);
extern int HUDDIAG_GetLastInput__Fv(void);
extern void LEVEL_RequestRestart__Fv(void);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ int RandomInt(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ void DestroyEnemies(ControllerParams *params)
{
    EnemySlot *slot;
    int i;

    for (i = 0; i < 12; i++) {
        slot = &((EnemySlot *)params->wave->state)[i];
        if (slot->moby != 0) {
            slot->flags |= 8;
            MOBY_DestroyMoby__FP4MobybN21(slot->moby, 1, 1, 1);
        }
    }
}

void HighStakesGBController_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerState *state = self->state;
    ControllerParams *params = self->params;

    HighStakesGB_UpdateEntryCam__Fv();
    if (G_highStakes_SkipFowardToArena1 && G_highStakes_SkipCurrentArenaChallenge &&
        !G_highStakes_SkipFowardToArena2 &&
        self->mode != 9 && self->mode != 6 && self->mode != 10 && self->phase == 0) {
        self->mode = 10;
        self->phase = 0xFF;
        state->arenaIndex = 0;
    } else if ((G_highStakes_SkipCurrentArenaChallenge || G_highStakes_SkipFowardToArena2) &&
               self->mode == 3 && self->phase == 0) {
        self->mode = 6;
        self->phase = 0xFF;
        state->arenaIndex = 0;
    }

    switch (self->mode) {
    case 0:
        break;
    case 1:
        self->mode = 2;
        break;
    case 2:
        self->mode = 3;
        break;
    case 3:
        if (self->phase == 0) {
            G_highStakes_SkipFowardToArena1 = 1;
        }
        if (self->phase == 1) {
            G_highStakes_SkipFowardToArena1 = 1;
            G_highStakes_SkipFowardToArena2 = 1;
            G_highStakes_SkipCurrentArenaChallenge = 0;
        }
        D_L15_00259870 = 0;
        state->arenaIndex = self->phase;
        state->arena = params->arenas[state->arenaIndex];
        self->mode = 4;
        state->enemyIndex = 0;
        if (((ArenaParams *)state->arena->params)->hazard != 0) {
            HighStakesGBWaveHazard_Activate__FP4Moby(((ArenaParams *)state->arena->params)->hazard);
        }
        if (params->triggers[state->arenaIndex] != 0) {
            ArenaFailureTrigger_StartChallenge__FP4MobyT0(params->triggers[state->arenaIndex], self);
        }
        PLAYER_Activate__FP6PLAYER(*(PLAYER **)params->playerBot->state);
        HighStakesGBClank_SetHP__FP4Mobyf(params->clank, 100.0f);
        HighStakesGBClank_EnterArena__FP4Moby(params->clank);
        state->field_20 = 20;
        break;
    case 4: {
        Moby *freeEntrances[6];
        int freeCount = 0;
        unsigned int enemy;
        int i;

        for (i = 0; i < 6; i++) {
            if (params->entrances[i]->mode == 0) {
                freeEntrances[freeCount++] = params->entrances[i];
            }
        }
        for (enemy = state->enemyIndex; enemy < ArenaWave_GetEnemyWaveCount__FP4Moby(state->arena); enemy++) {
            int pick = RandomInt(freeCount);
            Moby *spawner = ((ArenaParams *)state->arena->params)->spawners[enemy];

            if (spawner->type->id == 0x5F9635CB && ((SpawnerParams *)spawner->params)->hasEntrance) {
                Moby *entrance = ((SpawnerParams *)spawner->params)->entrance;

                if (entrance->mode == 0 &&
                    ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(state->arena, enemy, params->wave, entrance, 0)) {
                    unsigned int j;

                    for (j = 0; j < freeCount; j++) {
                        if (freeEntrances[j] == entrance) {
                            freeEntrances[j]->mode = 1;
                            freeEntrances[j] = freeEntrances[--freeCount];
                            break;
                        }
                    }
                    HighStakesGB_EntryCamOnce__FP7MATRIX4f(((SpawnerParams *)spawner->params)->camera, 50.0f);
                    HUDHELP_showHelp__FPCciUibT3(0, -0x2B, 0xFFFFFFFF, 1, 0);
                }
            } else {
                if (freeCount == 0) {
                    break;
                }
                if (!ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(state->arena, enemy, params->wave, freeEntrances[pick], 0)) {
                    state->enemyIndex++;
                    continue;
                }
                freeEntrances[pick]->mode = 1;
                freeEntrances[pick] = freeEntrances[--freeCount];
            }
            state->enemyIndex++;
        }
        if (state->enemyIndex == ArenaWave_GetEnemyWaveCount__FP4Moby(state->arena)) {
            state->enemyIndex = 0;
            self->timer = 5.0f;
            self->mode = 5;
        }
        break;
    }
    case 5:
        if (HighStakesGBClank_IsDead__FP4Moby(params->clank)) {
            self->mode = 8;
            DestroyEnemies(params);
        }
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            Moby *previous;

            self->timer = 0.0f;
            previous = state->arena;
            state->arena = GBArena_UpdateWait__FP4MobyN20b(self, previous, params->wave, 1);
            if (previous != 0 && state->arena != previous) {
                if (((ArenaParams *)previous->params)->hazard != 0) {
                    HighStakesGBWaveHazard_Deactivate__FP4Moby(((ArenaParams *)previous->params)->hazard);
                    if (state->arena != 0) {
                        if (((ArenaParams *)state->arena->params)->hazard != 0) {
                            HighStakesGBWaveHazard_Activate__FP4Moby(((ArenaParams *)state->arena->params)->hazard);
                        }
                        state->enemyIndex = 0;
                    }
                }
            }
        }
        break;
    case 6: {
        unsigned int i;

        self->mode = 9;
        self->timer = 75.0f;
        for (i = 0; i < D_L15_00298678[state->arenaIndex]; i++) {
            GadgetBot_StartCelebrate__FP4Moby(state->bots[i]);
        }
        GadgetBot_StartCelebrate__FP4Moby(params->playerBot);
        G_highStakes_SkipCurrentArenaChallenge = 1;
        break;
    }
    case 7:
        self->mode = 10;
        break;
    case 8:
        HighStakesGBClank_ExitArena__FP4Moby(params->clank);
        CONTROLLER_SetActiveContext__FUi(0x800);
        if (!HighStakesGBController_AllGBsDead__FP4Moby(self)) {
            HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0x3F7), GetStr__Fi(0x71F), 0);
        }
        if (HUDDIAG_GetLastInput__Fv() == 1 || HighStakesGBController_AllGBsDead__FP4Moby(self)) {
            LEVEL_RequestRestart__Fv();
        }
        break;
    case 9:
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            PLAYER *player;

            self->mode = 10;
            player = *(PLAYER **)state->playerMoby->state;
            PLAYER_Activate__FP6PLAYER(player);
            SetActiveState__12StateMachineP5State(&player->states, (State *)&player->stateIdle);
        }
        break;
    case 10: {
        unsigned int i;

        HighStakesGBClank_ExitArena__FP4Moby(params->clank);
        self->mode = 0;
        PLAYER_Activate__FP6PLAYER(*(PLAYER **)params->playerBot->state);
        for (i = 0; i < D_L15_00298678[state->arenaIndex]; i++) {
            if (state->bots[i] != 0) {
                MOBY_DestroyMoby__FP4MobybN21(state->bots[i], 1, 1, 1);
            }
            state->bots[i] = 0;
        }
        DestroyEnemies(params);
        if (state->onExit != 0) {
            PLAYER *player = *(PLAYER **)state->playerMoby->state;

            if (self->phase != 1) {
                PLAYER_Activate__FP6PLAYER(player);
                SetActiveState__12StateMachineP5State(&player->states, (State *)&player->stateIdle);
            }
            state->onExit();
        }
        break;
    }
    }
}
