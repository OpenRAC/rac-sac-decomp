/* GetDesiredState__16BoltThief_Hoover -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the state the machine wants next. When that is this state again and
 * its work is done, the state is begun anew and the hoover animation restarts.
 */

typedef struct State State;
typedef struct Moby Moby;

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
    Moby *moby;                     /* 0x10 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    const StateMethods *methods;    /* 0x08 */
};

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);

static __inline__ void BeginState(State *state)
{
    state->methods->begin.call((char *)state + state->methods->begin.offset);
}

static __inline__ void EndState(State *state)
{
    state->methods->end.call((char *)state + state->methods->end.offset);
}

State *GetDesiredState__16BoltThief_Hoover(State *self)
{
    StateMachine *machine = self->machine;
    StateData *data = machine->data;
    State *next = GetDesiredStateDefault__12StateMachine(machine);

    if (next == self && data->done) {
        Moby *moby = next->machine->moby;

        EndState(next);
        BeginState(next);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
    }
    return next;
}
