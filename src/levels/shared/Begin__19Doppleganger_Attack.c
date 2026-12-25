/* Begin__19Doppleganger_Attack -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the turning data of the attack and starts ranged fire unless the enemy slot
 * is already busy, then sets a flag byte in the state of the doppleganger.
 */

typedef struct AttackData {
    float angle; /* 0x00 */
    float speed; /* 0x04 */
    float timer; /* 0x08 */
    unsigned char facing; /* 0x0C */
} AttackData;

typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags; /* 0x1A */
    char pad_1C[0x4];
} EnemySlot;

typedef struct DopplegangerState {
    char pad_00[0x3C];
    unsigned char enemyIndex; /* 0x3C */
    char pad_3D[0x5F];
    unsigned char field_9C; /* 0x9C */
} DopplegangerState;

typedef struct Controller {
    char pad_00[0x58];
    EnemySlot *slots; /* 0x58 */
} Controller;

typedef struct DopplegangerParams {
    char pad_00[0x34];
    Controller *controller; /* 0x34 */
} DopplegangerParams;

typedef struct Moby {
    char pad_00[0x54];
    DopplegangerParams *params; /* 0x54 */
    DopplegangerState *state; /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    AttackData *data; /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern void EnemyController_StartRanged__FP4MobyUi(Controller *controller, unsigned int index);

static __inline__ EnemySlot *GetSlot(Controller *controller, unsigned int index)
{
    return &controller->slots[index];
}

static __inline__ int HasFlag(int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ int IsBusy(Controller *controller, unsigned int index)
{
    return HasFlag(GetSlot(controller, index)->flags, 5);
}

void Begin__19Doppleganger_Attack(State *self)
{
    AttackData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    DopplegangerParams *params = moby->params;
    DopplegangerState *state = moby->state;

    data->angle = 0.0f;
    data->speed = 0.0f;
    data->timer = 0.0f;
    data->facing = 0;
    if (!IsBusy(params->controller, state->enemyIndex)) {
        EnemyController_StartRanged__FP4MobyUi(params->controller, state->enemyIndex);
    }
    state->field_9C = 1;
}
