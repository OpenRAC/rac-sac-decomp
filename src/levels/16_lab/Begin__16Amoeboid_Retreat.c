/* Begin__16Amoeboid_Retreat -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the state: a ranged attack still held in the enemy controller is
 * stopped, then the amoeboid starts to back away.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Begin__21ArenaAmoeboid_Retreat.c.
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

typedef struct AmoeboidParams {
    char pad_00[0x4C];
    ControllerMoby *controller;             /* 0x4C */
} AmoeboidParams;

typedef struct AmoeboidData {
    char pad_00[0x3C];
    u32 slot;                               /* 0x3C */
} AmoeboidData;

typedef struct Moby {
    char pad_00[0x54];
    AmoeboidParams *params;                 /* 0x54 */
    AmoeboidData *data;                     /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct BackAway {
    int unk_00;
    StateMachine *machine;                  /* 0x04 */
} BackAway;

extern void EnemyController_StopRanged__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void Begin__8BackAway(BackAway *self);

static __inline__ int TestBit(int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ int IsAttacking(ControllerMoby *controller, u32 slot)
{
    return TestBit(controller->data->slots[slot].flags, 5);
}

void Begin__16Amoeboid_Retreat(BackAway *self)
{
    Moby *moby = self->machine->moby;
    AmoeboidParams *params = moby->params;
    AmoeboidData *data = moby->data;

    if (IsAttacking(params->controller, data->slot)) {
        EnemyController_StopRanged__FP4MobyUi(params->controller, data->slot);
    }
    Begin__8BackAway(self);
}
