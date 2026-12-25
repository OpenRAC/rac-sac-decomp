/* EnemyVan_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage reaction of the enemy van: damage of type 18 pushes it along, a hit by a
 * vehicle missile costs one of its lives, and the last one, or damage of type 8, blows it up.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct VanVars {
    char pad_00[0x34];
    VEC3 impulse;               /* 0x34 */
    char pad_40[0x68];
    float hitsLeft;             /* 0xA8 */
} VanVars;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    float posW;
    const MobyType *type;       /* 0x40 */
    char pad_44[0x14];
    VanVars *vars;              /* 0x58 */
} Moby;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void AddImpulse(VEC3 *out, const VEC4 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ int Explode(Moby *moby)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(3, &moby->pos);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    return 3;
}

int EnemyVan_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    VanVars *vars = moby->vars;

    if (type == 8)
        return Explode(moby);
    if (type == 18)
        AddImpulse(&vars->impulse, dir, 0.5f);
    if (source != 0 && source->type->id == 0x975DE41A) {
        vars->hitsLeft -= 1.0f;
        if (vars->hitsLeft <= 0.0f)
            return Explode(moby);
        return 2;
    }
    return 0;
}
