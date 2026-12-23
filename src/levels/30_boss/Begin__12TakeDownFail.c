/* Begin__12TakeDownFail -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places Klunk in front of the player, starts the animations and the button
 * prompt, and sets Klunk's joint and body flags for the takedown.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct ButtonConfig {
    float start;                    /* 0x0 */
    float end;                      /* 0x4 */
} ButtonConfig;

typedef struct StealthTakeDownButtonData {
    unsigned char buttons[4];       /* 0x0 */
    float scale;                    /* 0x4 */
    unsigned char current;          /* 0x8 */
    unsigned char failed;           /* 0x9 */
    char pad_0A[6];
} StealthTakeDownButtonData;

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct TakeDownFailData {
    AnimTranslator translator;          /* 0x00 */
    StealthTakeDownButtonData buttons;  /* 0x68 */
} TakeDownFailData;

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
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    KlunkParams *params;            /* 0x54 */
    KlunkState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    TakeDownFailData *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x0 */
    StateMachine *machine;          /* 0x4 */
} State;

typedef struct PlayerStateMachine {
    void *first;                    /* 0x0 */
} PlayerStateMachine;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_03C[0xA78];
    PlayerStateMachine states;      /* 0xAB4 */
    char pad_AB8[0x200];
    State takeDownState;            /* 0xCB8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern ButtonConfig D_L30_00298C40;
extern void SetActiveState__12StateMachineP5State(PlayerStateMachine *machine, State *state);
extern void AnimTranslator_Init__FP14AnimTranslatori(AnimTranslator *translator, int joint);
extern void Start__12TakeDownFail(State *self);
extern void StealthTakeDownButtonData_Init__FP25StealthTakeDownButtonDataPCQ221StealthTakeDownConfig12ButtonConfig(
    StealthTakeDownButtonData *buttons, const ButtonConfig *config);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ JointControl *GetJoint(Attachment *attachment, int joint)
{
    return &attachment->joints[joint];
}

static __inline__ void SetBodyFlag(KlunkBody *body, int flag)
{
    body->flags |= flag;
}

void Begin__12TakeDownFail(State *self)
{
    PLAYER *player = g_pActivePlayer;
    Moby *moby = self->machine->moby;
    TakeDownFailData *data = self->machine->data;
    KlunkState *state;

    SetActiveState__12StateMachineP5State(&player->states, &player->takeDownState);
    AnimTranslator_Init__FP14AnimTranslatori(&data->translator, 7);
    AddScaled(&moby->pos, &player->pos, (VEC3 *)&player->forward, 0.9f);
    Start__12TakeDownFail(self);
    StealthTakeDownButtonData_Init__FP25StealthTakeDownButtonDataPCQ221StealthTakeDownConfig12ButtonConfig(
        &data->buttons, &D_L30_00298C40);
    state = moby->state;
    if (moby->params->attachment != 0)
        GetJoint(moby->params->attachment, state->joint)->flags |= 0x10;
    SetBodyFlag(&state->body, 8);
}
