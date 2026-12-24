/* StaticMidge_Update__FP4Mobyf -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a static midge: unless it is in one of two states that ignore the
 * enemy controller, it starts or stops its chase to follow the wanted mode and
 * asks for the next chase action; then it runs its state machine.
 *
 * The mode is tested a second time once a change is known to be needed; the
 * original code repeats this test too.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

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

typedef struct State {
    char pad_00[0x74];
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
} StateMachine;

typedef struct Navigate {
    char pad_00[0x38];
    ControllerMoby *controller;             /* 0x38 */
} Navigate;

typedef struct MidgeData {
    char pad_00[0x30];
    int mode;                               /* 0x030, 3 is chasing */
    char pad_34[0x1F];
    u8 slot;                                /* 0x053 */
    char pad_54[4];
    StateMachine machine;                   /* 0x058 */
    char pad_60[0x148];
    State state_1A8;                        /* 0x1A8 */
    State state_21C;                        /* 0x21C */
    char pad_290[0x11C];
    int chaseAction;                        /* 0x3AC */
} MidgeData;

typedef struct MidgeMoby {
    char pad_00[0x54];
    Navigate *navigate;                     /* 0x54 */
    MidgeData *data;                        /* 0x58 */
} MidgeMoby;

extern void EnemyController_StartChase__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, u32 slot);
extern int Navigate_GetChaseAction__FP8NavigateP4MobyUiT1Ucffb(Navigate *navigate, MidgeMoby *moby,
    u32 flags, ControllerMoby *controller, u8 slot, float minScale, float maxScale, u8 force);
extern void Update__12StateMachinef(StateMachine *machine, float dt);

static __inline__ int IsFree(int attacking)
{
    return attacking ^ 1;
}

void StaticMidge_Update__FP4Mobyf(MidgeMoby *moby, float dt)
{
    MidgeData *data = moby->data;
    Navigate *navigate = moby->navigate;

    if (data->machine.current != &data->state_1A8 && data->machine.current != &data->state_21C) {
        int attacking = navigate->controller->data->slots[data->slot].flags & 1;

        if (data->mode == 3 ? IsFree(attacking) : attacking) {
            if (data->mode == 3) {
                EnemyController_StartChase__FP4MobyUi(navigate->controller, data->slot);
            } else {
                EnemyController_StopChase__FP4MobyUi(navigate->controller, data->slot);
            }
        }
        data->chaseAction = Navigate_GetChaseAction__FP8NavigateP4MobyUiT1Ucffb(navigate, moby, 0,
            navigate->controller, data->slot, 0.9f, 1.26f, 0);
    }
    Update__12StateMachinef(&data->machine, dt);
}
