/* End__12TakeDownFail -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops both animation translators, gives the controls back to the player,
 * restores Klunk's joint and body flags and turns the jet effect off.
 */

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct JointControl {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} JointControl;

typedef struct Attachment {
    char pad_00[0x58];
    JointControl *joints;           /* 0x58 */
} Attachment;

typedef struct KlunkParams {
    char pad_00[0x34];
    Attachment *attachment;         /* 0x34 */
} KlunkParams;

typedef struct KlunkBody {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} KlunkBody;

typedef struct KlunkState {
    char pad_00[0x84];
    int joint;                      /* 0x84 */
    KlunkBody body;                 /* 0x88 */
} KlunkState;

typedef struct Moby {
    char pad_00[0x54];
    KlunkParams *params;            /* 0x54 */
    KlunkState *state;              /* 0x58 */
} Moby;

typedef struct PlayerStateMachine {
    void *first;                    /* 0x0 */
} PlayerStateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x850];
    PlayerStateMachine states;      /* 0xAB4 */
    char pad_AB8[0x69C];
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

typedef struct EffectCallback {
    char pad_00[0x28];
    unsigned int sound;             /* 0x28 */
} EffectCallback;

extern PLAYER *g_pActivePlayer;
extern EffectCallback g_klunkJet;
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern void SetActiveState__12StateMachineP5State(PlayerStateMachine *machine, State *state);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int DetachEffect__14EffectCallbackP4Moby(EffectCallback *self, Moby *moby);

static __inline__ JointControl *GetJoint(Attachment *attachment, int joint)
{
    return &attachment->joints[joint];
}

static __inline__ void ClearBodyFlag(KlunkBody *body, int flag)
{
    body->flags &= ~flag;
}

static __inline__ void StopEffect(EffectCallback *self, Moby *moby)
{
    SOUND_StopPositionalSound__FUib(self->sound, 1);
    DetachEffect__14EffectCallbackP4Moby(self, moby);
}

void End__12TakeDownFail(State *self)
{
    PLAYER *player = g_pActivePlayer;
    Moby *moby = self->machine->moby;
    KlunkState *state = moby->state;
    KlunkParams *params = moby->params;

    AnimTranslator_Stop__FP14AnimTranslator(self->machine->data);
    AnimTranslator_Stop__FP14AnimTranslator(&player->translator);
    SetActiveState__12StateMachineP5State(&player->states, 0);
    CONTROLLER_SetActiveContext__FUi(2);
    if (params->attachment != 0)
        GetJoint(params->attachment, state->joint)->flags &= ~0x10;
    ClearBodyFlag(&state->body, 8);
    StopEffect(&g_klunkJet, player->moby);
}
