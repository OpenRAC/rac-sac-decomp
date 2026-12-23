/* Begin__20SpiderBot_RushAttack -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the state: a ranged attack still held in the enemy controller is
 * stopped, then the common arena state begins.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaReaperBeast_Term__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    u16 flags;                              /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];                   /* 0x000 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;                   /* 0x58 */
} ControllerMoby;

typedef struct EnemyData {
    char pad_00[0x20];
    ControllerMoby *controller;             /* 0x20 */
    char pad_24[0x1C];
    u32 slot;                               /* 0x40 */
} EnemyData;

typedef struct EnemyMoby {
    char pad_00[0x58];
    EnemyData *data;                        /* 0x58 */
} EnemyMoby;

typedef struct StateMachine {
    char pad_00[0x10];
    EnemyMoby *moby;                        /* 0x10 */
} StateMachine;

typedef struct ArenaState {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} ArenaState;

extern void EnemyController_StopRanged__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void Begin__15ArenaRushAttack(ArenaState *self);

static __inline__ int TestBit(int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ int IsAttacking(ControllerMoby *controller, u32 slot)
{
    return TestBit(controller->data->slots[slot].flags, 5);
}

void Begin__20SpiderBot_RushAttack(ArenaState *self)
{
    EnemyData *data = self->machine->moby->data;

    if (IsAttacking(data->controller, data->slot)) {
        EnemyController_StopRanged__FP4MobyUi(data->controller, data->slot);
    }
    Begin__15ArenaRushAttack(self);
}
