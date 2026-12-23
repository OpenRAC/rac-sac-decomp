/* Begin__11MissionFail -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the player's failure animation, puts the second state machine into its
 * first state, clears the failure data and ends any stealth.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

/* What the failed mission shows, filled in by whoever makes it fail. */
typedef struct FailData {
    Moby *moby;                     /* 0x00 */
    float time;                     /* 0x04 */
    int text;                       /* 0x08 */
    float fade;                     /* 0x0C */
    unsigned char fullFade;         /* 0x10 */
} FailData;

typedef struct StateMachine {
    char pad_00[0xC];
    FailData *data;                 /* 0x0C */
    struct PLAYER *player;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int anim;                       /* 0x3BC */
    char pad_3C0[0x980];
    StateMachine actions;           /* 0xD40 */
    State idle;                     /* 0xD54 */
} PLAYER;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void CLANKSTEALTH_BreakStealth__Fv(void);

static __inline__ void PlayAnim(PLAYER *player, int anim, float blend)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, 0, 1, 0.0f);
}

static __inline__ void ClearFailData(FailData *data)
{
    data->moby = 0;
    data->time = 0.0f;
    data->text = -1;
    data->fade = 0.0f;
    data->fullFade = 0;
}

void Begin__11MissionFail(State *self)
{
    PLAYER *player = self->machine->player;

    PlayAnim(player, 0xA1, 0.15f);
    SetActiveState__12StateMachineP5State(&player->actions, &player->idle);
    ClearFailData(self->machine->data);
    CLANKSTEALTH_BreakStealth__Fv();
}
