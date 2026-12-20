/* GetDesiredStateDefault__12StateMachine -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the machine's list of states and returns the first one whose
 * virtual entry test accepts, or null when none does.
 */

struct StateVtable {
    unsigned char prefix[0x10];
    short can_enter_adjustment;     /* 0x10 */
    int (*can_enter)(void *state);  /* 0x14 */
};

struct State {
    struct State *next;                /* 0x0 */
    unsigned char pad_04[0x4];
    const struct StateVtable *vtable;  /* 0x8 */
};

struct StateMachine {
    struct State *first; /* 0x0 */
};

struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self)
{
    struct State *state;

    for (state = self->first; state != 0; state = state->next) {
        const struct StateVtable *vtable = state->vtable;

        if (vtable->can_enter((unsigned char *)state + vtable->can_enter_adjustment)) {
            return state;
        }
    }
    return 0;
}
