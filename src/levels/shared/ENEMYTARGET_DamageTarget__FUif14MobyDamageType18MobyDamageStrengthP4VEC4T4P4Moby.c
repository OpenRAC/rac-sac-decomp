/* ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes damage on to the damage handler in the type of the moby that a target
 * record holds. The result of the handler is not used.
 */

typedef struct VEC4 VEC4;
typedef struct Moby Moby;
typedef int MobyDamageType;
typedef int MobyDamageStrength;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float amount, MobyDamageType type,
                  MobyDamageStrength strength, VEC4 *pos, VEC4 *dir,
                  Moby *source);   /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;        /* 0x40 */
};

typedef struct EnemyTarget {
    char pad_00[0x5C];
    Moby *moby;            /* 0x5C */
    float aimOffsetY;      /* 0x60 */
} EnemyTarget;             /* 0x64 */

extern EnemyTarget D_L01_0031AB40[];

void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
    unsigned int index, float amount, MobyDamageType type,
    MobyDamageStrength strength, VEC4 *pos, VEC4 *dir, Moby *source)
{
    Moby *moby = D_L01_0031AB40[index].moby;

    moby->type->damage(moby, amount, type, strength, pos, dir, source);
}
