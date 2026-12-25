/* Begin__16BoltThief_Attack -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the attack: starts the ranged attack slot of the thief in its enemy
 * controller unless it is already running, marks the thief and clears the attack's transient data.
 */

typedef struct RangedSlot {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[0x4];
} RangedSlot;

/* The part of the enemy controller's moby that is used here. */
typedef struct EnemyController {
    char pad_00[0x58];
    RangedSlot *slots;          /* 0x58 */
} EnemyController;

typedef struct BoltThiefParams {
    char pad_00[0x34];
    EnemyController *controller; /* 0x34 */
} BoltThiefParams;

typedef struct BoltThiefState {
    char pad_00[0x3C];
    unsigned char slot;         /* 0x3C */
    char pad_3D[0x8B];
    unsigned char unk_C8;       /* 0xC8 */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x54];
    BoltThiefParams *params;    /* 0x54 */
    BoltThiefState *state;      /* 0x58 */
} Moby;

typedef struct AttackData {
    float strafe[2];            /* 0x00 */
    float turnSpeed;            /* 0x08 */
    float turnAngle;            /* 0x0C */
    unsigned char shots;        /* 0x10 */
} AttackData;

typedef struct StateMachine {
    char pad_00[0xC];
    AttackData *data;              /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_Attack {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_Attack;

extern void EnemyController_StartRanged__FP4MobyUi(EnemyController *controller, unsigned int slot);

static __inline__ RangedSlot *GetSlot(EnemyController *controller, unsigned int index)
{
    return &controller->slots[index];
}

static __inline__ int IsRunning(const RangedSlot *slot)
{
    int flags = slot->flags;

    return (flags >> 5) & 1;
}

void Begin__16BoltThief_Attack(BoltThief_Attack *self)
{
    Moby *moby = self->machine->moby;
    AttackData *data = self->machine->data;
    BoltThiefState *state = moby->state;
    EnemyController *controller = moby->params->controller;

    if (!IsRunning(GetSlot(controller, state->slot))) {
        EnemyController_StartRanged__FP4MobyUi(controller, state->slot);
    }
    state->unk_C8 = 1;
    data->turnSpeed = 0.0f;
    data->turnAngle = 0.0f;
    data->strafe[0] = 0.0f;
    data->strafe[1] = 0.0f;
    data->shots = 0;
}
