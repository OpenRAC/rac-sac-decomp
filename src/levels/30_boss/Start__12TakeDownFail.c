/* Start__12TakeDownFail -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the failed takedown animations of Klunk and the player, both at one
 * and a half times the normal speed, and shows the timer bar.
 */

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct KlunkState {
    char pad_00[0x7C];
    int anim;                       /* 0x7C */
} KlunkState;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    KlunkState *state;              /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int anim;                       /* 0x3BC */
    char pad_3C0[0xD94];
    AnimTranslator translator;      /* 0x1154 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    AnimTranslator *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x0 */
    StateMachine *machine;          /* 0x4 */
} State;

extern PLAYER *g_pActivePlayer;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern void HUDTIMERBAR_InitBar__Fb(int enable);

static __inline__ void SetKlunkAnim(Moby *moby, int anim, float blend)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, blend, 0, 1, 0.0f);
}

static __inline__ void SetPlayerAnim(PLAYER *player, int anim, float blend)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, 0, 1, 0.0f);
}

void Start__12TakeDownFail(State *self)
{
    PLAYER *player = g_pActivePlayer;
    Moby *moby = self->machine->moby;
    AnimTranslator *translator = self->machine->data;

    SetKlunkAnim(moby, 0x7C, 0.125f);
    SetPlayerAnim(player, 0x7B, 0.15f);
    moby->anim->speed = 1.5f;
    player->moby->anim->speed = 1.5f;
    AnimTranslator_Start__FP14AnimTranslatorb(translator, 1);
    AnimTranslator_Start__FP14AnimTranslatorb(&player->translator, 1);
    HUDTIMERBAR_InitBar__Fb(1);
}
