/* Begin__18GadgetBotExitWheel -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the step out of the wheel, to the side on which the player stands. A
 * bot the player does not control also leaves the matching player state.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct State;
struct Moby;

typedef struct StateMachine {
    int field_00;
    struct State *active;           /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct ExitWheelData {
    float time;                     /* 0x00 */
    VEC2 direction;                 /* 0x04 */
    VEC2 start;                     /* 0x0C */
    VEC2 turnSpeed;                 /* 0x14 */
} ExitWheelData;

typedef struct GadgetBotData {
    char pad_000[0x38];
    StateMachine playerMachine;     /* 0x038 */
    char pad_04C[0xD0];
    State state11C;                 /* 0x11C */
    char pad_124[0x74];
    State state198;                 /* 0x198 */
} GadgetBotData;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    GadgetBotData *data;            /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern VEC3 g_zeroVec3;
typedef struct ActiveBot {
    Moby *moby;
} ActiveBot;

extern ActiveBot D_L04_00289A14;        /* the bot under the player's control */

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(const VEC4 *direction, const VEC2 *point);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ int IsInState(const StateMachine *machine, const State *state)
{
    return machine->active == state;
}

void Begin__18GadgetBotExitWheel(State *self)
{
    Moby *moby = self->machine->moby;
    ExitWheelData *data = self->machine->data;
    GadgetBotData *bot = moby->data;
    VEC2 toPlayer;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x12, 0.125f, 0, 1, 0.0f);

    toPlayer.x = g_pActivePlayer->pos.x - moby->pos.x;
    toPlayer.y = g_pActivePlayer->pos.z - moby->pos.z;
    if (GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(&moby->forward, &toPlayer)) {
        data->direction.x = moby->right.x;
        data->direction.y = moby->right.z;
    } else {
        data->direction.x = -moby->right.x;
        data->direction.y = -moby->right.z;
    }
    data->time = 0.0f;
    data->turnSpeed.x = g_zeroVec3.x;
    data->turnSpeed.y = g_zeroVec3.z;
    data->start.x = moby->pos.x;
    data->start.y = moby->pos.z;

    if (moby != D_L04_00289A14.moby && IsInState(&bot->playerMachine, &bot->state198))
        SetActiveState__12StateMachineP5State(&bot->playerMachine, &bot->state11C);
}
