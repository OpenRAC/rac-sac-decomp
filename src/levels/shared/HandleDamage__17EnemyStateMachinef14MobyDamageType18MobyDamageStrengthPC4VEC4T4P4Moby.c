/* HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Offers a blow to the active state first and then to every other state of the machine,
 * and returns the first answer other than -1 (not handled).
 */

struct Moby;
struct State;

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct StateDamageMethod {
    short offset;
    short pad_02;
    int (*call)(void *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source);
} StateDamageMethod;

typedef struct StateTable {
    char pad_00[0x70];
    StateDamageMethod handleDamage;     /* 0x70 */
} StateTable;

typedef struct State {
    struct State *next;         /* 0x00 */
    int unk_04;
    const StateTable *table;    /* 0x08 */
} State;

typedef struct EnemyStateMachine {
    State *first;               /* 0x00 */
    State *active;              /* 0x04 */
} EnemyStateMachine;

static __inline__ int State_HandleDamage(State *state, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source)
{
    return state->table->handleDamage.call((char *)state + state->table->handleDamage.offset, amount, type, strength, pos, dir, source);
}

static __inline__ int IsHandled(int result)
{
    return result != -1;
}

int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(EnemyStateMachine *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source)
{
    State *state;

    if (self->active != 0) {
        int result;

        result = State_HandleDamage(self->active, amount, type, strength, pos, dir, source);
        if (IsHandled(result))
            return result;
    }
    for (state = self->first; state != 0; state = state->next) {
        if (state != self->active) {
            int result;

            result = State_HandleDamage(state, amount, type, strength, pos, dir, source);
            if (result != -1)
                return result;
        }
    }
    return -1;
}
