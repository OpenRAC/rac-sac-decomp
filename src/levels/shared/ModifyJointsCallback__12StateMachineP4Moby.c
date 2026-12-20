/* ModifyJointsCallback__12StateMachineP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the moby's joint-modification callback to the active state, if any.
 */

struct Moby;

struct StateVtableEntry {
    short delta;
    short index;
    void (*method)(void *receiver, struct Moby *moby);
};

struct StateVtable {
    char pad_00[0x40];
    struct StateVtableEntry callback; /* 0x40 */
};

struct State {
    char pad_00[0x8];
    struct StateVtable *vtable; /* 0x8 */
};

struct StateMachine {
    char pad_00[0x4];
    struct State *current; /* 0x4 */
};

void ModifyJointsCallback__12StateMachineP4Moby(struct StateMachine *self, struct Moby *moby)
{
    struct State *state = self->current;

    if (state) {
        struct StateVtable *vtable = state->vtable;

        vtable->callback.method((char *)state + vtable->callback.delta, moby);
    }
}
