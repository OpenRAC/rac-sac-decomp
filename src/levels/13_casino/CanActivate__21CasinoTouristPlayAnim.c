/* CanActivate__21CasinoTouristPlayAnim -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The animation can start when no state has to come before it, or that state is the machine's
 * current one, and when the state's second check allows it. The machine is read before the test
 * whether a state is required.
 */

typedef struct State State;

typedef struct StateVtbl {
    char pad_00[0x78];
    short delta;                            /* 0x78 */
    short index;                            /* 0x7A */
    int (*call)(void *self);                /* 0x7C */
} StateVtbl;

typedef struct StateMachine {
    char pad_00[4];
    State *current;                         /* 0x04 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    const StateVtbl *vtbl;                  /* 0x08 */
    char pad_0C[8];
    State *required;                        /* 0x14 */
};

/* A boolean result, kept as the byte it is. */
typedef struct Bool {
    unsigned char value;                    /* 0x00 */
} Bool;

static __inline__ int CanActivate2(State *self)
{
    return self->vtbl->call((char *)self + self->vtbl->delta);
}

int CanActivate__21CasinoTouristPlayAnim(State *self)
{
    StateMachine *machine = self->machine;
    Bool result;

    result.value = 0;
    if ((self->required == 0 || self->required == machine->current) && CanActivate2(self))
        result.value = 1;
    return result.value;
}
