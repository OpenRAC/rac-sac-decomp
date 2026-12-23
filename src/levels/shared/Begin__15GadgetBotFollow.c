/* Begin__15GadgetBotFollow -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts following: takes up the chase, sets the running animation for the speed of the
 * bot and remembers where it started.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct BotState {
    char pad_000[0x208];
    unsigned int chaseIndex;        /* 0x208 */
} BotState;

typedef struct BotParams {
    char pad_00[0x1C];
    float speed;                    /* 0x1C */
    char pad_20[0x14];
    Moby *controller;               /* 0x34 */
} BotParams;

typedef struct FollowData {
    int stuckFrames;                /* 0x00 */
    VEC3 lastPos;                   /* 0x04 */
} FollowData;

typedef struct State {
    char pad_00[4];
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *data;                     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int index);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int index);
extern void GadgetBot_UpdateRunAnim__FP4Mobyff(Moby *moby, float speed, float blend);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__15GadgetBotFollow(State *self)
{
    Moby *moby = self->machine->moby;
    FollowData *data = self->machine->data;
    BotParams *params = moby->params;
    BotState *state = moby->state;

    EnemyController_StartChase__FP4MobyUi(params->controller, state->chaseIndex);
    EnemyController_UpdateChase__FP4MobyUi(params->controller, state->chaseIndex);
    GadgetBot_UpdateRunAnim__FP4Mobyff(moby, params->speed, 0.01f);
    Copy(&data->lastPos, &moby->pos);
    data->stuckFrames = 0;
}
