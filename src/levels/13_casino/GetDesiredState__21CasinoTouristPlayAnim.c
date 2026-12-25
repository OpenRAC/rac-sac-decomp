/* GetDesiredState__21CasinoTouristPlayAnim -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state until its animation has finished, then takes the
 * follow-up state if that one can start, otherwise the machine's default.
 */

typedef struct Moby Moby;
typedef struct State State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct StateMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    int (*function)(void *self);            /* 0x04 */
} StateMethod;

typedef struct StateVtable {
    StateMethod unk_00[2];                  /* 0x00 */
    StateMethod canActivate;                /* 0x10 */
} StateVtable;

struct State {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const StateVtable *vtbl;                /* 0x08 */
    const void *config;                     /* 0x0C */
    State *next;                            /* 0x10 */
};

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

static __inline__ int CanActivate(State *self)
{
    return self->vtbl->canActivate.function((char *)self + self->vtbl->canActivate.delta);
}

State *GetDesiredState__21CasinoTouristPlayAnim(State *self)
{
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1)) {
        if (self->next != 0 && CanActivate(self->next))
            return self->next;
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
