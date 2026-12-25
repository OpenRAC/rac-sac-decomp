/* HandleDamage__18OperaAlienLargeBudf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the damage from the health of the alien and returns 2 while this
 * state is the current one; returns -1 otherwise.
 */

struct VEC4;

typedef struct Moby {
    char pad_00[0x58];
    float *state;                       /* 0x58, starts with the health */
} Moby;

typedef struct StateMachine {
    char pad_00[0x04];
    struct OperaAlienLargeBud *current; /* 0x04 */
    char pad_08[0x08];
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct OperaAlienLargeBud {
    char pad_00[0x04];
    StateMachine *machine;              /* 0x04 */
} OperaAlienLargeBud;

int HandleDamage__18OperaAlienLargeBudf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    OperaAlienLargeBud *self, float damage, int type, int strength,
    const struct VEC4 *direction, const struct VEC4 *impact, Moby *source)
{
    if (self->machine->current == self) {
        *self->machine->moby->state -= damage;
        return 2;
    }
    return -1;
}
