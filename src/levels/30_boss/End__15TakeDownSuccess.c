/* End__15TakeDownSuccess -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the successful takedown: gives the player control back, kills the
 * enemy, frees its path node, sometimes shows a hint and stops the jet.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimState;

typedef struct State State;

typedef struct PathNode {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[0x4];
} PathNode;                         /* 0x20 */

typedef struct Path {
    char pad_00[0x58];
    PathNode *nodes;                /* 0x58 */
} Path;

typedef struct EnemyParams {
    char pad_00[0x34];
    Path *path;                     /* 0x34 */
} EnemyParams;

typedef struct EnemyTarget {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} EnemyTarget;

typedef struct EnemyState {
    char pad_00[0x7C];
    int anim;                       /* 0x7C */
    char pad_80[0x4];
    int pathNode;                   /* 0x84 */
    EnemyTarget target;             /* 0x88 */
} EnemyState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    AnimState *anim;                /* 0x48 */
    char pad_4C[0x8];
    EnemyParams *params;            /* 0x54 */
    EnemyState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    AnimTranslator *translator;     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

struct State {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
};

typedef struct PLAYER {
    char pad_0000[0x30];
    VEC3 pos;                       /* 0x0030 */
    char pad_003C[0x224];
    Moby *moby;                     /* 0x0260 */
    char pad_0264[0x158];
    int anim;                       /* 0x03BC */
    char pad_03C0[0x6F4];
    StateMachine states;            /* 0x0AB4 */
    char pad_0AC8[0x1F0];
    State takeDown;                 /* 0x0CB8 */
    char pad_0CC0[0x494];
    AnimTranslator translator;      /* 0x1154 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

typedef struct EffectCallback {
    char pad_00[0x28];
    unsigned int sound;             /* 0x28 */
} EffectCallback;

extern EffectCallback g_klunkJet;
extern const char D_L30_00295B90[];

extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *source, unsigned int attack, unsigned int kind, VEC3 *dir, VEC3 *pos, Moby *target);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int rand(void);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int DetachEffect__14EffectCallbackP4Moby(EffectCallback *self, Moby *moby);

static __inline__ PathNode *GetNode(Path *path, int index)
{
    return &path->nodes[index];
}

static __inline__ void ClearFlags(EnemyTarget *target, int flags)
{
    target->flags &= ~flags;
}

static __inline__ void StopJet(EffectCallback *jet, Moby *moby)
{
    SOUND_StopPositionalSound__FUib(jet->sound, 1);
    DetachEffect__14EffectCallbackP4Moby(jet, moby);
}

void End__15TakeDownSuccess(State *self)
{
    PLAYER *player = g_pActivePlayer;
    Moby *moby = self->machine->moby;
    AnimTranslator *translator = self->machine->translator;
    EnemyParams *params = moby->params;
    EnemyState *state = moby->state;

    AnimTranslator_Stop__FP14AnimTranslator(translator);
    AnimTranslator_Stop__FP14AnimTranslator(&player->translator);
    SetActiveState__12StateMachineP5State(&player->states, 0);
    ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(player->moby, 0xDD406F08, 0xE63C2CCE, 0, &moby->pos, moby);
    CONTROLLER_SetActiveContext__FUi(2);

    if (params->path != 0) {
        GetNode(params->path, state->pathNode)->flags &= ~0x10;
    }
    ClearFlags(&state->target, 8);

    if (rand() * (1.0f / 2147483648.0f) < 0.25f) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x1D0);
        HUDHELP_showHelp__FPCciUibT3(D_L30_00295B90, -0x1D0, 0xFFFFFFFF, 0, 0);
    }
    StopJet(&g_klunkJet, moby);
}
