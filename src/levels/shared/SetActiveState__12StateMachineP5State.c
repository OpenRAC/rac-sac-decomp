/* SetActiveState__12StateMachineP5State -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the active state, remembers it as the previous state, makes the
 * given state active and begins it.
 */

struct StateVtableEntry {
    short delta;
    short index;
    void (*method)(void *receiver);
};

struct StateVtable {
    char pad_00[0x20];
    struct StateVtableEntry begin; /* 0x20 */
    char pad_28[0x20];
    struct StateVtableEntry end; /* 0x48 */
};

struct State {
    char pad_00[0x8];
    struct StateVtable *vtable; /* 0x8 */
};

struct StateMachine {
    char pad_00[0x4];
    struct State *current; /* 0x4 */
    struct State *previous; /* 0x8 */
};

void SetActiveState__12StateMachineP5State(struct StateMachine *self, struct State *state)
{
    if (self->current) {
        struct State *old = self->current;

        old->vtable->end.method((char *)old + old->vtable->end.delta);
    }
    self->previous = self->current;
    self->current = state;
    if (state) {
        state->vtable->begin.method((char *)state + state->vtable->begin.delta);
    }
}
