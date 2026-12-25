/* HandleDamage__21GadgetBotStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Offers a hit on the gadget bot to its current state, then to all the others,
 * and returns the first answer; -1 means that no state handled it.
 */

struct Moby;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct StateDamageMethod {
    short offset, pad_02;
    int (*call)(void *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source);
} StateDamageMethod;

typedef struct StateTable {
    char pad_00[0x80];
    StateDamageMethod handleDamage; /* 0x80 */
} StateTable;

typedef struct State {
    struct State *next;             /* 0x00 */
    struct GadgetBotStateMachine *machine;  /* 0x04 */
    const StateTable *table;        /* 0x08 */
} State;

typedef struct GadgetBotStateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} GadgetBotStateMachine;

static __inline__ int IsHandled(int result)
{
    return result != -1;
}

int HandleDamage__21GadgetBotStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(GadgetBotStateMachine *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source)
{
    State *state;

    if (self->current) {
        State *current = self->current;
        int result = current->table->handleDamage.call((char *)current + current->table->handleDamage.offset, amount, type, strength, pos, dir, source);

        if (IsHandled(result))
            return result;
    }
    for (state = self->first; state; state = state->next) {
        if (state != self->current) {
            int result = state->table->handleDamage.call((char *)state + state->table->handleDamage.offset, amount, type, strength, pos, dir, source);

            if (result != -1)
                return result;
        }
    }
    return -1;
}
