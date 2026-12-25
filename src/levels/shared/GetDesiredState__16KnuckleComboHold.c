/* GetDesiredState__16KnuckleComboHold -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state while it can be active, else asks for the default state.
 */

typedef struct State State;
typedef struct StateMachine StateMachine;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*func)();                  /* 0x04 */
} VMethod;

struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const VMethod *vtbl;            /* 0x08 */
};

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

static __inline__ int CanActivate(State *self)
{
    return self->vtbl[2].func((char *)self + self->vtbl[2].delta);
}

State *GetDesiredState__16KnuckleComboHold(State *self)
{
    if (CanActivate(self))
        return self;
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
