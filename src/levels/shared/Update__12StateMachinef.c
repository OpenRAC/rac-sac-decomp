/* Update__12StateMachinef -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the timers of all states, changes state when one is wanted, then
 * updates the active state.
 */

typedef struct State State;

typedef struct StateVtable {
    char pad_00[0x28];
    short timestepDelta;            /* 0x28 */
    short timestepIndex;            /* 0x2A */
    void (*timestep)(void *state, float dt); /* 0x2C */
    short updateDelta;              /* 0x30 */
    short updateIndex;              /* 0x32 */
    void (*update)(void *state, float dt); /* 0x34 */
} StateVtable;

struct State {
    State *next;                    /* 0x00 */
    char pad_04[4];
    const StateVtable *vtable;      /* 0x08 */
};

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

extern void Timestep__12StateMachinef(StateMachine *self, float dt);
extern void ChangeStates__12StateMachine(StateMachine *self);

void Update__12StateMachinef(StateMachine *self, float dt)
{
    Timestep__12StateMachinef(self, dt);
    ChangeStates__12StateMachine(self);
    if (self->current != 0) {
        State *state = self->current;

        state->vtable->update((char *)state + state->vtable->updateDelta, dt);
    }
}
