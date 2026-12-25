/* GetDesiredState__23HenchbotHighStakes_Turn -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the turn while it can be active, else returns the default state of
 * the owner's state machine.
 */

typedef struct State State;
typedef struct StateMachine StateMachine;

typedef struct StateVtbl {
    char pad_00[0x10];
    short canActivateDelta;         /* 0x10 */
    short canActivateIndex;         /* 0x12 */
    int (*canActivate)(State *self);    /* 0x14 */
} StateVtbl;

struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    const StateVtbl *vtbl;          /* 0x08 */
};

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__23HenchbotHighStakes_Turn(State *self)
{
    if (self->vtbl->canActivate((State *)((char *)self + self->vtbl->canActivateDelta)))
        return self;
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
