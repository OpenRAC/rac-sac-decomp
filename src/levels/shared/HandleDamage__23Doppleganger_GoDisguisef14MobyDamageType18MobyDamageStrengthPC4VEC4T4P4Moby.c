/* HandleDamage__23Doppleganger_GoDisguisef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lowers the health by the damage and destroys the doppleganger when none is left.
 * Returns 3 when destroyed and 2 when only hurt.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct DopplegangerState {
    float health;                   /* 0x00 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_GoDisguise {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} Doppleganger_GoDisguise;

extern void Doppleganger_Destroy__FP4Moby(Moby *moby);

int HandleDamage__23Doppleganger_GoDisguisef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    Doppleganger_GoDisguise *self, float damage, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    Moby *moby = self->machine->moby;
    DopplegangerState *state = moby->state;

    state->health -= damage;
    if (state->health <= 0.0f) {
        Doppleganger_Destroy__FP4Moby(moby);
        return 3;
    }
    return 2;
}
