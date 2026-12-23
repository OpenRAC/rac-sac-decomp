/* End__19Doppleganger_Attack -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the attack state: if the enemy still holds its ranged attack slot, tells
 * the enemy controller to stop the attack.
 * Adapted from rac-sac-decomp src/levels/shared/ArenaAmoeboid_Term__FP4Moby.c.
 */

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;                   /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];                   /* 0x000 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;                   /* 0x58 */
} ControllerMoby;

typedef struct EnemyParams {
    char pad_00[0x34];
    ControllerMoby *controller;             /* 0x34 */
} EnemyParams;

typedef struct EnemyState {
    char pad_00[0x3C];
    unsigned char slot;                     /* 0x3C */
} EnemyState;

typedef struct EnemyMoby {
    char pad_00[0x54];
    EnemyParams *params;                    /* 0x54 */
    EnemyState *state;                      /* 0x58 */
} EnemyMoby;

typedef struct StateMachine {
    char pad_00[0x10];
    EnemyMoby *moby;                        /* 0x10 */
} StateMachine;

typedef struct AttackState {
    int field_00;
    StateMachine *machine;                  /* 0x04 */
} AttackState;

extern void EnemyController_StopRanged__FP4MobyUi(ControllerMoby *controller, unsigned int slot);

static __inline__ int TestBit(int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ int IsAttacking(ControllerMoby *controller, unsigned int slot)
{
    return TestBit(controller->data->slots[slot].flags, 5);
}

void End__19Doppleganger_Attack(AttackState *self)
{
    EnemyMoby *moby = self->machine->moby;
    ControllerMoby *controller = moby->params->controller;
    unsigned int slot = moby->state->slot;

    if (IsAttacking(controller, slot)) {
        EnemyController_StopRanged__FP4MobyUi(controller, slot);
    }
}
