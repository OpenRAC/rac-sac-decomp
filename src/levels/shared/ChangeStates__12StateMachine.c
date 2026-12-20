/* ChangeStates__12StateMachine -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the active state (or, without one, the default search) for the
 * desired state and switches to it when it differs from the active one.
 */

struct StateVtable {
    unsigned char prefix[0x8];
    short get_desired_adjustment;               /* 0x8 */
    struct State *(*get_desired)(void *state);  /* 0xC */
};

struct State {
    unsigned char prefix[0x8];
    const struct StateVtable *vtable; /* 0x8 */
};

struct StateMachine {
    unsigned char pad_00[0x4];
    struct State *active; /* 0x4 */
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *self, struct State *state);

void ChangeStates__12StateMachine(struct StateMachine *self)
{
    struct State *active = self->active;
    struct State *desired;

    if (active != 0) {
        const struct StateVtable *vtable = active->vtable;
        desired = vtable->get_desired((unsigned char *)active + vtable->get_desired_adjustment);
    } else {
        desired = GetDesiredStateDefault__12StateMachine(self);
    }
    if (desired != self->active) {
        SetActiveState__12StateMachineP5State(self, desired);
    }
}
