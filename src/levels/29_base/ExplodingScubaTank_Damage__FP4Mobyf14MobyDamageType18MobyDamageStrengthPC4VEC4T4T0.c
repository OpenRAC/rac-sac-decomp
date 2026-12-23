/* ExplodingScubaTank_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reacts to a hit: only a player weapon, and any damage type but one, sets the
 * tank off. Returns 3 when the hit was taken, 0 when it was ignored.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    int flags;                      /* 0x64 */
} Moby;

extern int ExplodingScubaTank_WasDamagedByPlayerWeapon__FP4Moby(const Moby *moby);

/* The one damage type the tank withstands. */
static __inline__ int CanBeSetOff(int type)
{
    return type != 0x13;
}

int ExplodingScubaTank_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *source)
{
    if (ExplodingScubaTank_WasDamagedByPlayerWeapon__FP4Moby(source) && CanBeSetOff(type)) {
        self->mode = 1;
        self->flags &= ~0x10;
        return 3;
    }
    return 0;
}
