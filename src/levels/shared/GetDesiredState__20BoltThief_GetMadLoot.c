/* GetDesiredState__20BoltThief_GetMadLoot -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the state the machine wants next. When that is this state again and
 * its work is done, the state is ended and begun anew.
 */

typedef struct State State;

/* One entry of a virtual table. */
typedef struct VirtualMethod {
    short offset;
    short index;
    void (*call)(void *self);
} VirtualMethod;

typedef struct StateMethods {
    VirtualMethod slot_00[4];
    VirtualMethod begin;            /* 0x20 */
    VirtualMethod slot_28[4];
    VirtualMethod end;              /* 0x48 */
} StateMethods;

typedef struct StateData {
    char pad_00[0x34];
    unsigned char done;             /* 0x34 */
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;                /* 0x0C */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    const StateMethods *methods;    /* 0x08 */
};

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

static __inline__ void BeginState(State *state)
{
    state->methods->begin.call((char *)state + state->methods->begin.offset);
}

static __inline__ void EndState(State *state)
{
    state->methods->end.call((char *)state + state->methods->end.offset);
}

State *GetDesiredState__20BoltThief_GetMadLoot(State *self)
{
    StateMachine *machine = self->machine;
    StateData *data = machine->data;
    State *next = GetDesiredStateDefault__12StateMachine(machine);

    if (next == self && data->done) {
        EndState(next);
        BeginState(next);
    }
    return next;
}
