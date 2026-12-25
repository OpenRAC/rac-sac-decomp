/* HandleDamage__6CPDialf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts this state when damage of type 8 arrives and returns 3; returns 0 while
 * the state already runs and -1 for any other damage.
 */

struct Moby;
struct VEC4;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    void *data;                 /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

int HandleDamage__6CPDialf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(State *self, float damage, int type, int strength,
    const struct VEC4 *pos, const struct VEC4 *dir, struct Moby *source)
{
    if (self->machine->current == self) {
        return 0;
    }
    if (type == 8) {
        SetActiveState__12StateMachineP5State(self->machine, self);
        return 3;
    }
    return -1;
}
