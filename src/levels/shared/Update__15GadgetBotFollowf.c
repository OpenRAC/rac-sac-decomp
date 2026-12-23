/* Update__15GadgetBotFollowf -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows the player: next to the gadget wheel the bot heads for a point in
 * front of it, otherwise it uses the ordinary chase logic.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;


typedef struct Moby {
    VEC3 side;               /* 0x00 */
    char pad_0C[0x24];
    VEC3 pos;                /* 0x30 */
    char pad_3C[0x18];
    struct Navigate *params; /* 0x54 */
    struct BotState *state;  /* 0x58 */
} Moby;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller; /* 0x34 */
} Navigate;

typedef struct BotState {
    char pad_000[0x208];
    unsigned int index; /* 0x208 */
} BotState;

typedef struct FollowData {
    float speed;   /* 0x00 */
    VEC3 velocity; /* 0x04 */
} FollowData;

typedef struct StateMachine {
    char pad_00[0xC];
    FollowData *data; /* 0x0C */
    Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct GadgetBotFollow {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} GadgetBotFollow;

extern float D_L04_002CCC40[];

extern Moby *GadgetBot_IsPlayerInWheel__Fv(void);
extern void GadgetBotWheel_GetDir__FP4MobyP4VEC3(Moby *wheel, VEC3 *dir);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int index);
extern void GadgetBot_UpdateFollowLogic__FP4MobyPfP4VEC3(Moby *moby, float *speed, VEC3 *velocity);

void Update__15GadgetBotFollowf(GadgetBotFollow *self, float dt)
{
    Moby *moby = self->machine->moby;
    FollowData *data = self->machine->data;
    BotState *state = moby->state;
    Navigate *navigate = moby->params;
    Moby *wheel = GadgetBot_IsPlayerInWheel__Fv();

    if (wheel != 0) {
        VEC3 pos;
        VEC3 dir;
        unsigned int index;
        float distance;

        pos.y = moby->pos.y;
        pos.x = wheel->pos.x + wheel->side.x * -1.2f;
        pos.z = wheel->pos.z + wheel->side.z * -1.2f;
        index = state->index;
        GadgetBotWheel_GetDir__FP4MobyP4VEC3(wheel, &dir);
        distance = D_L04_002CCC40[index];
        pos.x += dir.x * distance;
        pos.z += dir.z * distance;
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 1);
    } else {
        EnemyController_UpdateChase__FP4MobyUi(navigate->controller, state->index);
    }
    GadgetBot_UpdateFollowLogic__FP4MobyPfP4VEC3(moby, &data->speed, &data->velocity);
}
