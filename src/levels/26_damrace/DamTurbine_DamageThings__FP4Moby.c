/* DamTurbine_DamageThings__FP4Moby -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hurts every moby that can be damaged within two units of the turbine and pushes
 * it aside; returns whether anything was hit. The height of the push direction is
 * computed and then replaced by a fixed one, and the fourth components of the
 * position and the direction are stored without being read here. The
 * result of the damage call is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    struct MobyType *type;          /* 0x40 */
} Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float amount, int kind, int flags, const VEC4 *pos, const VEC4 *dir,
        Moby *source);              /* 0x20 */
} MobyType;

extern int G_levelId;

extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max,
    const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);

int DamTurbine_DamageThings__FP4Moby(Moby *self)
{
    Moby *found[32];
    VEC4 pos;
    const VEC4 *center = &self->pos;
    int hit = 0;
    float amount = ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(0, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32,
        (const VEC3 *)center, 2.0f, 0x29, 1, 0x8002, 1);
    int i;

    pos.w = 1.0f;
    pos.x = center->x;
    pos.y = center->y;
    pos.z = center->z;
    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby->type->damage && moby != self) {
            const VEC4 *target = &moby->pos;
            VEC4 dir;
            float length;
            float scale;

            dir.w = 1.0f;
            dir.x = target->x - center->x;
            dir.y = target->y - center->y;
            dir.z = target->z - center->z;
            dir.y = 0.3f;
            length = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            scale = 1.0f / length;
            dir.x = scale * dir.x;
            dir.y = scale * dir.y;
            dir.z = scale * dir.z;
            VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f((VEC3 *)&dir, (const VEC3 *)&dir, 1.57079637f);
            hit = 1;
            moby->type->damage(moby, amount, 0x12, 2, &pos, &dir, self);
        }
    }
    return hit;
}
