/* DoDamage__14AcidFoodSplash -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the mobys standing in the splash, away from its centre; the active
 * player takes the level's hazard damage and is poisoned.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(struct Moby *moby, float amount, int type, int strength, const VEC4 *position,
                   const VEC4 *direction, struct Moby *source); /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct AcidFoodSplash {
    char pad_00[0x14];
    float radius;                   /* 0x14 */
    float damage;                   /* 0x18 */
    char pad_1C[0x30];
    VEC3 pos;                       /* 0x4C */
} AcidFoodSplash;

struct MobyPoisonConfig;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern struct MobyPoisonConfig D_L03_00296D00;

extern float sqrtf(float x);
extern unsigned char GLOBALVARS_IsInReplayMode__Fv(void);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level,
                                                                           unsigned char replay);
extern void MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(Moby *moby, const struct MobyPoisonConfig *config);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ int FindMobys(Moby **mobys, const VEC3 *pos, float radius)
{
    return MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        mobys, 32, pos, radius, 0x29, 1, 0xAE3E, 1);
}

void DoDamage__14AcidFoodSplash(AcidFoodSplash *self)
{
    Moby *mobys[32];
    VEC4 center;
    int count = FindMobys(mobys, &self->pos, self->radius * 1.6875f);
    int i;

    center.w = 1.0f;
    Copy((VEC3 *)&center, &self->pos);
    for (i = 0; i < count; i++) {
        Moby *moby = mobys[i];

        if (moby->type->damage != 0 && moby->type->id != 0xE58DCD01 && moby->type->id != 0xF1B2B8B2
            && !(moby->pos.y > self->pos.y + 0.5f)) {
            float damage = self->damage;
            VEC4 direction;
            float squared;

            if (moby == g_pActivePlayer->moby) {
                damage = ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(
                    0, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(moby, &D_L03_00296D00);
            }
            direction.w = 1.0f;
            Subtract((VEC3 *)&direction, &moby->pos, &self->pos);
            squared = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
            if (!(squared < 9.53674316e-07f)) {
                float scale = 1.0f / sqrtf(squared);

                direction.x *= scale;
                direction.y *= scale;
                direction.z *= scale;
            }
            moby->type->damage(moby, damage, 0, 0, &center, &direction, 0);
        }
    }
}
