/* Finished__12ChuuninDeath -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the death of the enemy: kills the copies that are still active,
 * explodes and finishes like the basic death, whose result is not used.
 */

typedef struct State {
    int unk_00; /* 0x00 */
    struct StateMachine *machine; /* 0x04 */
    const void *vtbl; /* 0x08 */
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

typedef struct ChuuninContent {
    char pad_00[0xA4];
    ChuuninClone clone; /* 0xA4 */
} ChuuninContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    ChuuninContent *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

extern void Chuunin_KillClone__FP4Mobyb(Moby *moby, int notifyParent);
extern void Chuunin_Explode__FP4Moby(Moby *moby);
extern int Finished__10BasicDeath(State *self);

int Finished__12ChuuninDeath(State *self)
{
    Moby *moby = self->machine->moby;
    ChuuninContent *state = moby->state;

    if (moby->mode != 4) {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            Moby *child = state->clone.children[i];

            if (child != 0 && (child->flags & 1)) {
                Chuunin_KillClone__FP4Mobyb(child, 0);
            }
        }
    }
    Chuunin_Explode__FP4Moby(moby);
    Finished__10BasicDeath(self);
    return 0;
}
