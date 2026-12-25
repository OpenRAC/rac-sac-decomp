/* Begin__12BalconyDeath -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the phase of the dying moby: phase 2 when the previous state is the one
 * kept in this state, otherwise phase 0 unless the moby is in phase 1, the fall.
 */

typedef struct State State;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x1D];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[8];
    State *previous;                        /* 0x08 */
    int unk_0C;
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct BalconyDeath {
    int unk_00;
    StateMachine *machine;                  /* 0x04 */
    char pad_08[8];
    State *state_10;                        /* 0x10 */
} BalconyDeath;

extern void Begin__16ReallyBasicDeath(BalconyDeath *self);

void Begin__12BalconyDeath(BalconyDeath *self)
{
    Moby *moby = self->machine->moby;

    if (self->machine->previous == self->state_10) {
        moby->phase = 2;
        moby->flags |= 0x20;
    } else if (moby->phase != 1) {
        moby->phase = 0;
    }
    Begin__16ReallyBasicDeath(self);
}
