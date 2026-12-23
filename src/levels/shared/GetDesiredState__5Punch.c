/* GetDesiredState__5Punch -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state to follow a punch: the next punch of the combo when the
 * button was pressed in time, the default state when the animation is over.
 */

typedef struct Moby Moby;
typedef struct State State;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct Control {
    char pad_00[0x18];
    unsigned int pressed;                   /* 0x18 */
} Control;

typedef struct Fighter {
    char pad_00[0x80];
    Control control;                        /* 0x80 */
    char pad_9C[0x260 - 0x9C];
    Moby *moby;                             /* 0x260 */
} Fighter;

typedef struct Shared {
    char pad_00[0x28];
    unsigned char punchQueued;              /* 0x28 */
} Shared;

typedef struct StateMachine {
    char pad_00[0xC];
    Shared *shared;                         /* 0x0C */
    Fighter *owner;                         /* 0x10 */
} StateMachine;

struct State {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const VMethod *vtbl;                    /* 0x08 */
};

typedef struct PunchConfig {
    char pad_00[0x10];
    float queueStart;                       /* 0x10 */
    float chainStart;                       /* 0x14 */
    float chainEnd;                         /* 0x18 */
    unsigned int buttons;                   /* 0x1C */
    char pad_20[0x3C];
    float cancelTime;                       /* 0x5C */
} PunchConfig;

typedef struct Punch {
    State base;                             /* 0x00 */
    const PunchConfig *config;              /* 0x0C */
    State *nextPunch;                       /* 0x10 */
    State *moveState;                       /* 0x14 */
} Punch;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__5Punch(Punch *self)
{
    Fighter *owner = self->base.machine->owner;
    Control *control = &owner->control;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(owner->moby);

    if (self->nextPunch != 0 && time <= self->config->chainEnd) {
        Shared *shared = self->base.machine->shared;

        if (time >= self->config->queueStart && (control->pressed & self->config->buttons)) {
            shared->punchQueued = 1;
        }
        if (time >= self->config->chainStart && shared->punchQueued) {
            State *next = self->nextPunch;

            if (next->vtbl[2].func((char *)next + next->vtbl[2].delta)) {
                return self->nextPunch;
            }
        }
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(owner->moby, 1)) {
        return GetDesiredStateDefault__12StateMachine(self->base.machine);
    }
    if (time >= self->config->cancelTime) {
        State *next = GetDesiredStateDefault__12StateMachine(self->base.machine);

        if (next != self->moveState) {
            return next;
        }
    }
    return &self->base;
}
