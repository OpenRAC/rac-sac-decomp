/* Level08Turret_BurnWithinSphere__FPC4VEC3P4MobyUiUiUi -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the mobys within a distance of 1 of a point, except the given one, with
 * the damage of hazard 0, a tenth of it for category 1, and sets those that can
 * burn on fire.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

struct Moby;
struct PLAYER;
typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;

typedef int (*HitFn)(float amount, struct Moby *target, int type, int strength, const VEC4 *pos,
                     const VEC4 *dir, struct Moby *source);

typedef struct CollisionInfo {
    char pad_00[0x60];
    int flammable;              /* 0x60 */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;   /* 0x10 */
    char pad_14[0xC];
    HitFn hit;                  /* 0x20 */
    char pad_24[0x27];
    unsigned char category;     /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[4];
    MobyType *type;             /* 0x40 */
} Moby;

extern int G_levelId;
extern const MobyFlameConfig D_L22_0027D118;
extern const MobyFlameEffect G_mobyFlameDefaultEffect;

extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags,
    int category);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, const MobyFlameConfig *config, float damage, unsigned int gadget, struct PLAYER *player,
    int strength, int spread, const MobyFlameEffect *effect, const VEC3 *pos);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Leaves a vector that is too short unchanged. */
static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 1.0f / 1048576.0f)) {
        float inv = 1.0f / sqrtf(lengthSquared);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void Level08Turret_BurnWithinSphere__FPC4VEC3P4MobyUiUiUi(const VEC3 *center, Moby *self, unsigned int formFlags,
                                                          unsigned int typeFlags, unsigned int ignoreFlags)
{
    Moby *found[32];
    VEC4 pos;
    int count;
    int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        found, 32, center, 1.0f, formFlags, typeFlags, ignoreFlags, 1);
    pos.w = 1.0f;
    Copy((VEC3 *)&pos, center);
    for (i = 0; i < count; i++) {
        Moby *target = found[i];

        if (target != self && target->type->hit != 0) {
            VEC4 dir;
            float damage;

            dir.w = 1.0f;
            Sub((VEC3 *)&dir, &target->pos, center);
            Normalize((VEC3 *)&dir);
            damage = ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(
                0, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            if (target->type->category == 1) {
                damage *= 0.1f;
            }
            target->type->hit(damage, target, 0, 1, &pos, &dir, self);
            if (target->type->collision->flammable != 0) {
                MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
                    target, &D_L22_0027D118, 0.0f, 0, 0, 0, 1, &G_mobyFlameDefaultEffect, 0);
            }
        }
    }
}
