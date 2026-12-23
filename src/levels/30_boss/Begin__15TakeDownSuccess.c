/* Begin__15TakeDownSuccess -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the successful takedown: plays the paired animations, places the
 * player in front of the enemy, reserves the path node and shows the hint.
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
extern const char D_L30_00295B78[];
extern unsigned char D_L30_0030822C;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void AnimTranslator_Init__FP14AnimTranslatori(AnimTranslator *translator, int joint);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, const VEC3 *dir, float scale)
{
    out->x = v->x + dir->x * scale;
    out->y = v->y + dir->y * scale;
    out->z = v->z + dir->z * scale;
}

static __inline__ void PlayAnim(Moby *moby, unsigned int anim, float blend)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, blend, 0, 1, 0.0f);
}

static __inline__ PathNode *GetNode(Path *path, int index)
{
    return &path->nodes[index];
}

static __inline__ void SetFlags(EnemyTarget *target, int flags)
{
    target->flags |= flags;
}

void Begin__15TakeDownSuccess(State *self)
{
    PLAYER *player = g_pActivePlayer;
    Moby *moby = self->machine->moby;
    AnimTranslator *translator = self->machine->translator;
    EnemyState *state = moby->state;

    SetActiveState__12StateMachineP5State(&player->states, &player->takeDown);

    moby->state->anim = 0x7B;
    PlayAnim(moby, 0x7B, 0.125f);
    player->anim = 0x7C;
    PlayAnim(player->moby, 0x7C, 0.15f);
    moby->anim->speed = 1.15f;
    player->moby->anim->speed = 1.15f;

    AnimTranslator_Init__FP14AnimTranslatori(translator, 7);
    AnimTranslator_Start__FP14AnimTranslatorb(translator, 1);
    AnimTranslator_Start__FP14AnimTranslatorb(&player->translator, 1);
    AddScaled(&player->pos, &moby->pos, &moby->forward, 0.9f);

    if (moby->params->path != 0) {
        GetNode(moby->params->path, state->pathNode)->flags |= 0x10;
    }
    SetFlags(&state->target, 8);

    if (!GLOBAL_GetFlagBit__FUiUc(0x1F, 7)) {
        D_L30_0030822C = 0x80;
    }
    HUDHELP_showHelp__FPCciUibT3(D_L30_00295B78, -0x1CF, 0xFFFFFFFF, 0, 0);
}
