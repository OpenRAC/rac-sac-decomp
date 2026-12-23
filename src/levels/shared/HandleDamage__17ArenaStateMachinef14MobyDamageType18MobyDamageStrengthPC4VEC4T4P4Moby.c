/* HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Offers a hit to the current state, then to the other states in turn, and
 * returns the first answer other than -1, or -1 when no state takes it.
 */

typedef struct VEC4 VEC4;
typedef struct Moby Moby;

typedef struct StateVTable {
    char pad_00[0x58];
    short delta;                    /* 0x58 */
    short index;                    /* 0x5A */
    int (*handleDamage)(void *self, float damage, int type, int strength,
                        const VEC4 *pos, const VEC4 *dir, Moby *source);    /* 0x5C */
} StateVTable;

typedef struct State {
    struct State *next;             /* 0x00 */
    void *machine;                  /* 0x04 */
    StateVTable *vtable;            /* 0x08 */
} State;

typedef struct ArenaStateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} ArenaStateMachine;

int HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    ArenaStateMachine *self, float damage, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    State *state;

    if (self->current != 0) {
        int result = self->current->vtable->handleDamage((char *)self->current + self->current->vtable->delta,
                                                         damage, type, strength, pos, dir, source);
        int handled = result != -1;

        if (handled) {
            return result;
        }
    }
    for (state = self->first; state != 0; state = state->next) {
        if (state != self->current) {
            int result = state->vtable->handleDamage((char *)state + state->vtable->delta,
                                                 damage, type, strength, pos, dir, source);
            if (result != -1) {
                return result;
            }
        }
    }
    return -1;
}
