/* VehicleMine_DealDamage__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages what is close to the mine and returns whether anything was hurt.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int types,
    unsigned int unk_5, unsigned int unk_6, int damageType, int strength, unsigned int groups);

int VehicleMine_DealDamage__FP4Moby(Moby *self)
{
    return GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&self->pos,
        0.5f, 1.0f, self, 0x69, 1, 2, 0, 2, 0);
}
