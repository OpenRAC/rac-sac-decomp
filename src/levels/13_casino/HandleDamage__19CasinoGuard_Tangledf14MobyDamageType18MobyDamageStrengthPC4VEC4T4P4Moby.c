/* HandleDamage__19CasinoGuard_Tangledf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes a hit on to the vine trap state; the hit does no damage while the
 * guard is still tangled in the vines. Returns the result of that state.
 */

typedef struct VEC4 VEC4;
typedef struct Moby Moby;
typedef struct CasinoGuard_Tangled CasinoGuard_Tangled;

typedef struct StateMachine {
    CasinoGuard_Tangled *first;             /* 0x00 */
    CasinoGuard_Tangled *current;           /* 0x04 */
} StateMachine;

struct CasinoGuard_Tangled {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
};

extern int HandleDamage__14TangleVineTrapf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    CasinoGuard_Tangled *self, float damage, int type, int strength,
    const VEC4 *position, const VEC4 *direction, Moby *source);

int HandleDamage__19CasinoGuard_Tangledf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    CasinoGuard_Tangled *self, float damage, int type, int strength,
    const VEC4 *position, const VEC4 *direction, Moby *source)
{
    if (self->machine->current == self)
        damage = 0.0f;
    return HandleDamage__14TangleVineTrapf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        self, damage, type, strength, position, direction, source);
}
