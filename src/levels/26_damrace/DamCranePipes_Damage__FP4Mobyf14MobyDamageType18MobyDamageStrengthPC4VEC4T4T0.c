/* DamCranePipes_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Answers a hit on the pipes: hits of type 2 are ignored, the first other hit
 * moves the pipes from mode 0 to mode 1 and returns 2, and later hits return 1.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

int DamCranePipes_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    if (type == 2) {
        return 0;
    }
    if (self->mode == 0) {
        self->mode = 1;
        return 2;
    }
    return 1;
}
