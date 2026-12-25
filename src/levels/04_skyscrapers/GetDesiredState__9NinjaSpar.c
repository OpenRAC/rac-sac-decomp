/* GetDesiredState__9NinjaSpar -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the alert to its highest level when the player enters the trigger of the
 * sparring ninjas; otherwise picks the state of the current alert level.
 */

typedef struct Moby Moby;
typedef struct Trigger Trigger;
typedef struct State State;

typedef struct Alert_Data {
    char pad_00[0x10];
    int threatLevel;                        /* 0x10 */
    char pad_14[0x4];
} Alert_Data;

typedef struct AlertBehaviorData {
    Alert_Data *alert;                      /* 0x00 */
    char pad_04[0x8];
    State *idle;                            /* 0x0C */
    State *suspicious;                      /* 0x10 */
    State *searching;                       /* 0x14 */
    State *attack;                          /* 0x18 */
} AlertBehaviorData;

typedef struct NinjaParams {
    char pad_00[0x34];
    Moby *alertMoby;                        /* 0x34 */
    char pad_38[0x10];
    const Trigger *trigger;                 /* 0x48 */
} NinjaParams;

typedef struct NinjaState {
    char pad_00[0x34];
    Alert_Data alert;                       /* 0x34 */
} NinjaState;

struct Moby {
    char pad_00[0x54];
    NinjaParams *params;                    /* 0x54 */
    NinjaState *state;                      /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *actor;                            /* 0x10 */
} StateMachine;

typedef struct NinjaSpar {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x4];
    AlertBehaviorData *behavior;            /* 0x0C */
} NinjaSpar;

extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int target, const Trigger *trigger);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *alertMoby, Moby *moby, Alert_Data *alert, int level, const void *pos);

State *GetDesiredState__9NinjaSpar(NinjaSpar *self)
{
    Moby *moby = self->machine->actor;
    NinjaParams *params = moby->params;
    NinjaState *state = moby->state;

    if (params->trigger != 0 && ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(0, params->trigger)) {
        Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alertMoby, self->machine->actor, &state->alert, 3, 0);
        return self->behavior->attack;
    }
    switch (self->behavior->alert->threatLevel) {
    case 0:
        return self->behavior->idle;
    case 2:
        return self->behavior->searching;
    case 1:
        return self->behavior->suspicious;
    case 3:
        return self->behavior->attack;
    }
    return 0;
}
