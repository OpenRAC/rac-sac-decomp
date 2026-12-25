/* Begin__15NinjaSuspicious -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the ninja's chase when its slot of the enemy controller has one, then
 * starts the common suspicious state.
 */

typedef struct ControllerSlot {
    char pad_00[0x1A];
    unsigned short flags;                   /* 0x1A */
    char pad_1C[0x4];
} ControllerSlot;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerSlot *slots;                  /* 0x58 */
} ControllerMoby;

typedef struct NinjaParams {
    char pad_00[0x38];
    ControllerMoby *controller;             /* 0x38 */
} NinjaParams;

typedef struct NinjaState {
    char pad_00[0x2D0];
    unsigned char slot;                     /* 0x2D0 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x54];
    NinjaParams *params;                    /* 0x54 */
    NinjaState *state;                      /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *actor;                            /* 0x10 */
} StateMachine;

typedef struct NinjaSuspicious {
    char pad_00[0x4];
    StateMachine *machine;                  /* 0x04 */
} NinjaSuspicious;

extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, unsigned int slot);
extern void Begin__15AlertSuspicious(NinjaSuspicious *self);

static __inline__ ControllerSlot *GetSlot(const ControllerMoby *controller, unsigned int slot)
{
    return &controller->slots[slot];
}

void Begin__15NinjaSuspicious(NinjaSuspicious *self)
{
    Moby *moby = self->machine->actor;
    NinjaParams *params = moby->params;
    NinjaState *state = moby->state;

    if (GetSlot(params->controller, state->slot)->flags & 1) {
        EnemyController_StopChase__FP4MobyUi(params->controller, state->slot);
    }
    Begin__15AlertSuspicious(self);
}
