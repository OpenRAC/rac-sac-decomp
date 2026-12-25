/* Activate__9GBP_WheelP4MobyPC4VEC3 -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the bot into a wheel at the given offset if this state can start and
 * the current one allows it through its method at 0x70. Returns whether it did.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;
typedef struct State State;

typedef struct WheelData {
    char pad_00[0x18];
    VEC3 offset;                /* 0x18 */
    Moby *wheel;                /* 0x24 */
} WheelData;

typedef struct StateMachine {
    State *first;               /* 0x00 */
    State *current;             /* 0x04 */
    State *previous;            /* 0x08 */
    WheelData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GadgetBot {
    char pad_00[0x38];
    StateMachine machine;       /* 0x38 */
} GadgetBot;

struct Moby {
    char pad_00[0x58];
    GadgetBot *bot;             /* 0x58 */
};

typedef struct VirtualMethod {
    short offset;               /* 0x00 */
    short index;                /* 0x02 */
    int (*call)(void *self);    /* 0x04 */
} VirtualMethod;

typedef struct StateVtbl {
    char pad_00[0x10];
    VirtualMethod canActivate;  /* 0x10 */
    char pad_18[0x58];
    VirtualMethod method_70;    /* 0x70 */
} StateVtbl;

struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    const StateVtbl *vtbl;      /* 0x08 */
};

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ int CanActivate(State *self)
{
    return self->vtbl->canActivate.call((char *)self + self->vtbl->canActivate.offset);
}

static __inline__ int CallMethod70(State *self)
{
    return self->vtbl->method_70.call((char *)self + self->vtbl->method_70.offset);
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Activate__9GBP_WheelP4MobyPC4VEC3(State *self, Moby *wheel, const VEC3 *offset)
{
    StateMachine *machine = &self->machine->moby->bot->machine;
    WheelData *data;

    if (!CanActivate(self))
        return 0;
    if (CallMethod70(machine->current)) {
        SetActiveState__12StateMachineP5State(machine, self);
        data = self->machine->data;
        data->wheel = wheel;
        CopyVec3(&data->offset, offset);
        return 1;
    }
    return 0;
}
