/* StartJump__27HenchbotGondola_GondolaJump15GondolaJumpTypeb -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the gondola to jump to by the type of the jump and a random place on it, then
 * starts the jump, at once or after a wait.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct HenchbotState {
    char pad_00[0x20];
    Moby *controller;               /* 0x20 */
    char pad_24[0x70];
    Moby *gondola;                  /* 0x94 */
} HenchbotState;

struct Moby {
    char pad_00[0x58];
    HenchbotState *state;           /* 0x58 */
};

typedef struct JumpData {
    float timer;                    /* 0x00 */
    Moby *gondola;                  /* 0x04 */
    unsigned int substate;          /* 0x08 */
    VEC3 start;                     /* 0x0C */
    VEC3 end;                       /* 0x18 */
} JumpData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_GondolaJump {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_GondolaJump;

extern Moby *Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(Moby *controller);
extern Moby *Lvl04GondalaCombatCtrl_GetRandEntryGondola__FP4Moby(Moby *controller);
extern int Lvl04ChaseGondola_IsGondolaAdj__FP4MobyT0b(Moby *gondola, Moby *other, int flag);
extern Moby *Lvl04ChaseGondola_GetCommonAdjGondola__FP4MobyT0b(Moby *gondola, Moby *other, int flag);
extern Moby *Lvl04ChaseGondola_GetRandAdjGondola__FP4Mobyb(Moby *gondola, int flag);
extern void Lvl04ChaseGondola_GetRandPosOnGondola__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position, int flag);
extern void ChangeSubstate__27HenchbotGondola_GondolaJumpUi(HenchbotGondola_GondolaJump *self, unsigned int substate);

void StartJump__27HenchbotGondola_GondolaJump15GondolaJumpTypeb(HenchbotGondola_GondolaJump *self, int type, int wait)
{
    JumpData *data = self->machine->data;
    HenchbotState *state = self->machine->moby->state;

    switch (type) {
    case 0:
        data->gondola = Lvl04GondalaCombatCtrl_GetRandEntryGondola__FP4Moby(state->controller);
        break;
    case 1: {
        Moby *playerGondola = Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(state->controller);

        if (Lvl04ChaseGondola_IsGondolaAdj__FP4MobyT0b(state->gondola, playerGondola, 0)) {
            data->gondola = playerGondola;
        } else {
            data->gondola = Lvl04ChaseGondola_GetCommonAdjGondola__FP4MobyT0b(state->gondola, playerGondola, 0);
            if (data->gondola == 0) {
                data->gondola = Lvl04ChaseGondola_GetRandAdjGondola__FP4Mobyb(state->gondola, 0);
            }
        }
        break;
    }
    case 2:
        data->gondola = Lvl04ChaseGondola_GetRandAdjGondola__FP4Mobyb(state->gondola, 0);
        break;
    }
    Lvl04ChaseGondola_GetRandPosOnGondola__FP4MobyP4VEC3b(data->gondola, &data->end, 1);
    if (wait) {
        ChangeSubstate__27HenchbotGondola_GondolaJumpUi(self, 0);
    } else {
        data->timer = 0.0f;
        ChangeSubstate__27HenchbotGondola_GondolaJumpUi(self, 1);
    }
}
