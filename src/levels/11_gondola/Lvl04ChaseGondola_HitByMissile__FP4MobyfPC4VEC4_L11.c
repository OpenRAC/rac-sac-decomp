/* Lvl04ChaseGondola_HitByMissile__FP4MobyfPC4VEC4 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hurts what is near the impact and makes the gondola fall if it is not falling yet.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct GondolaParams *params;   /* 0x54 */
    struct GondolaState *state;     /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

extern void GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId,
    unsigned int damageFlags, unsigned int damageAmount, int type, int strength,
    unsigned int extra);
extern void Lvl04ChaseGondola_CareenAndExplode__FP4MobyPC4VEC4f(Moby *self, const VEC4 *hitPos, float damage);

void Lvl04ChaseGondola_HitByMissile__FP4MobyfPC4VEC4(Moby *self, float damage, const VEC4 *hitPos)
{
    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
        (const VEC3 *)hitPos, 1.0f, damage, self, 0x29, 1, 0xAE3E, 0, 2, 0);
    if (self->mode != 1) {
        Lvl04ChaseGondola_CareenAndExplode__FP4MobyPC4VEC4f(self, hitPos, damage);
    }
}
