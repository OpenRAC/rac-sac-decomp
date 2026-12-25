/* Update__25HenchbotHighStakes_Plaquef -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows the path to the plaque. When there is no Clank and every other
 * henchbot of the controller is after a plaque too, this one gives its plaque
 * up and becomes idle.
 */

typedef struct Moby Moby;
typedef struct State State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
};

typedef struct PlaqueParams {
    char pad_00[0x4C];
    Moby *clank;                    /* 0x4C */
    char pad_50[4];
    unsigned char wantsPlaque;      /* 0x54 */
} PlaqueParams;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];           /* 0x00 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;           /* 0x58 */
} ControllerMoby;

typedef struct PlaqueVars {
    char pad_00[0x20];
    ControllerMoby *controller;     /* 0x20 */
    char pad_24[0x44];
    StateMachine machine;           /* 0x68 */
    State idle;                     /* 0x7C */
} PlaqueVars;

struct Moby {
    char pad_00[0x54];
    PlaqueParams *params;           /* 0x54 */
    PlaqueVars *vars;               /* 0x58 */
};

extern void Update__18HenchbotFollowPathf(State *self, float dt);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ Moby *GetSlotMoby(ControllerMoby *controller, int i)
{
    return controller->data->slots[i].moby;
}

/* Tells whether another henchbot of the controller is not after a plaque. */
static __inline__ int HasFreeHenchbot(PlaqueVars *vars, Moby *self)
{
    int found = 0;
    int i;

    for (i = 0; i < 12; i++) {
        Moby *other = GetSlotMoby(vars->controller, i);

        if (other != 0 && other != self && !other->params->wantsPlaque) {
            found = 1;
            break;
        }
    }
    return found;
}

void Update__25HenchbotHighStakes_Plaquef(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    PlaqueParams *params = moby->params;
    PlaqueVars *vars = moby->vars;

    Update__18HenchbotFollowPathf(self, dt);
    if (params->clank == 0) {
        if (!HasFreeHenchbot(vars, moby)) {
            params->wantsPlaque = 0;
            SetActiveState__12StateMachineP5State(&vars->machine, &vars->idle);
        }
    }
}
