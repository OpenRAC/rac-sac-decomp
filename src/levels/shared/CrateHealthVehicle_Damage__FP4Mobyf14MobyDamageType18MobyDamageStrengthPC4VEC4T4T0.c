/* CrateHealthVehicle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage callback of a vehicle health crate: any damage breaks it, silently
 * for damage type 10. Returns 3 when the crate broke and 0 otherwise.
 */

struct VEC4;

typedef struct CrateHealthVehicleState {
    char pad_00[0x34];
    unsigned char spawned;      /* 0x34 */
} CrateHealthVehicleState;

typedef struct Moby {
    char pad_00[0x58];
    CrateHealthVehicleState *state;     /* 0x58 */
} Moby;

extern int CrateHealthVehicle_Break__FP4MobybN21(Moby *self, int flag, int silent, int destroy);

int CrateHealthVehicle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength,
    const struct VEC4 *pos, const struct VEC4 *dir, Moby *source)
{
    return CrateHealthVehicle_Break__FP4MobybN21(self, 0, type == 10, self->state->spawned) ? 3 : 0;
}
