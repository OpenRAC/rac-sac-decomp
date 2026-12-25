/* NotifyChildDied__12ChuuninClone -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts one child less; without any left the enemy starts cloning again,
 * unless it cannot, already does or is reacting to a hit.
 */

typedef struct StateVtbl {
    char pad_00[0x10];
    short canActivateOffset; /* 0x10 */
    short pad_12;
    int (*canActivate)(void *self); /* 0x14 */
} StateVtbl;

typedef struct State {
    int unk_00; /* 0x00 */
    struct StateMachine *machine; /* 0x04 */
    const StateVtbl *vtbl; /* 0x08 */
} State;

typedef struct StateMachine {
    char pad_00[0x4];
    State *current; /* 0x04 */
    char pad_08[0x4];
    void *data; /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

/* The state that spawns copies of the enemy. */
typedef struct ChuuninClone {
    State base; /* 0x00 */
    struct ChuuninClone *parent; /* 0x0C */
    struct Moby *children[2]; /* 0x10 */
    unsigned char spawnsLeft; /* 0x18 */
    signed char numChildren; /* 0x19 */
} ChuuninClone;

extern int Chuunin_IsInHitReact__FP4Moby(struct Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ int CanActivate(State *self)
{
    return self->vtbl->canActivate((char *)self + self->vtbl->canActivateOffset);
}

void NotifyChildDied__12ChuuninClone(ChuuninClone *self)
{
    struct Moby *moby = self->base.machine->moby;
    State *current;

    self->numChildren--;
    current = self->base.machine->current;
    if (self->numChildren <= 0) {
        if (CanActivate(&self->base) && current != &self->base && !Chuunin_IsInHitReact__FP4Moby(moby)) {
            SetActiveState__12StateMachineP5State(self->base.machine, &self->base);
        }
    }
}
