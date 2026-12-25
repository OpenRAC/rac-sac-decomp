/* GetDesiredState__10NinjaReset -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the reset animation is over, picks the state that belongs to the ninja's
 * mode, makes it the idle state of the alert behavior and returns it. Until then the
 * reset state stays.
 */

typedef struct State {
    void *vtable;                           /* 0x00 */
    void *machine;                          /* 0x04 */
} State;

typedef struct Alert_Data {
    char pad_00[0x10];
    int threatLevel;                        /* 0x10 */
} Alert_Data;

typedef struct AlertBehaviorData {
    Alert_Data *alert;                      /* 0x00 */
    char pad_04[0x8];
    State *idle;                            /* 0x0C */
    State *suspicious;                      /* 0x10 */
    State *searching;                       /* 0x14 */
    State *attack;                          /* 0x18 */
} AlertBehaviorData;

typedef struct NinjaState {
    char pad_00[0x34];
    Alert_Data alert;                       /* 0x34 */
    AlertBehaviorData behavior;             /* 0x48 */
    State idle;                             /* 0x64 */
    char pad_6C[0x10];
    State hideIdle;                         /* 0x7C */
    char pad_84[0x18];
    State wander;                           /* 0x9C */
    char pad_A4[0x164];
    State climbRoof;                        /* 0x208 */
    char pad_210[0x10];
    State spar;                             /* 0x220 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    NinjaState *state;                      /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *actor;                            /* 0x10 */
} StateMachine;

typedef struct NinjaReset {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaReset;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

State *GetDesiredState__10NinjaReset(NinjaReset *self)
{
    NinjaState *state = self->machine->actor->state;
    Moby *moby = self->machine->actor;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 0 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        State **idle = &state->behavior.idle;

        switch (moby->mode) {
        case 0:
            return *idle = &state->idle;
        case 1:
            return *idle = &state->hideIdle;
        case 2:
            return *idle = &state->wander;
        case 3:
        case 4:
            return *idle = &state->spar;
        case 5:
            state->alert.threatLevel = 0;
            return *idle = &state->climbRoof;
        }
    }
    return (State *)self;
}
