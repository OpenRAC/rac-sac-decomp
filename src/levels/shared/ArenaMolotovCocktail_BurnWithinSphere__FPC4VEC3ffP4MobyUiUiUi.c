/* ArenaMolotovCocktail_BurnWithinSphere__FPC4VEC3ffP4MobyUiUiUi -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every object inside a sphere, sets fire to those that can burn, and counts the
 * hits that return 3 for a skill point in the prison level.
 * The w components of the position and of the direction are set to 1 and not read here.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby Moby;

typedef int (*HitFn)(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir,
                     Moby *source);

typedef struct CollisionInfo {
    char pad_00[0x60];
    int burnable;                   /* 0x60 */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;       /* 0x10 */
    char pad_14[0xC];
    HitFn hit;                      /* 0x20 */
    char pad_24[0x27];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;                 /* 0x40 */
};

typedef struct SkillPointTempData {
    char pad_00[0x9];
    unsigned char count;            /* 0x09 */
    char pad_0A[0x3];
    unsigned char state;            /* 0x0D */
} SkillPointTempData;

typedef struct PLAYER PLAYER;
typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;

extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern const MobyFlameConfig g_arenaMolotovCocktail_mobyFlameConfig;
extern const MobyFlameEffect D_L03_00297438;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *center, float radius, int formFlags, int typeFlags,
    int ignoreFlags, int category);
extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, const MobyFlameConfig *config, float damage, unsigned int flags, PLAYER *player,
    int strength, int attached, const MobyFlameEffect *effect, const VEC3 *offset);

static __inline__ int IsRunning(int state)
{
    return state >= 1 && state < 0x40;
}

static __inline__ void Normalize(VEC4 *out, const VEC4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (squared < 9.53674316e-07f)
        return;
    inverse = 1.0f / sqrtf(squared);
    out->x = v->x * inverse;
    out->y = v->y * inverse;
    out->z = v->z * inverse;
}

void ArenaMolotovCocktail_BurnWithinSphere__FPC4VEC3ffP4MobyUiUiUi(
    const VEC3 *center, float radius, float damage, Moby *source, unsigned int formFlags,
    unsigned int typeFlags, unsigned int ignoreFlags)
{
    Moby *mobys[32];
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        mobys, 32, center, radius, formFlags, typeFlags, ignoreFlags, 1);
    VEC4 pos;
    int i;

    pos.w = 1.0f;
    pos.x = center->x;
    pos.y = center->y;
    pos.z = center->z;
    for (i = 0; i < count; i++) {
        Moby *moby = mobys[i];

        if (moby->type->hit != 0) {
            const VEC3 *mobyPos = &moby->pos;
            VEC4 dir;
            MobyType *type;
            float amount;
            int attackType;
            int strength;
            int result;

            dir.w = 1.0f;
            dir.x = mobyPos->x - center->x;
            dir.y = mobyPos->y - center->y;
            dir.z = mobyPos->z - center->z;
            Normalize(&dir, &dir);
            type = moby->type;
            amount = damage;
            if (type->category == 1)
                amount *= 0.1f;
            attackType = ENEMYSTATS_GetAttackType__FUiUiUib(0x250A8150, 0xADF3C65D, G_levelId,
                                                            GLOBALVARS_IsInReplayMode__Fv());
            strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x250A8150, 0xADF3C65D, G_levelId,
                                                              GLOBALVARS_IsInReplayMode__Fv());
            result = type->hit(moby, amount, attackType, strength, &pos, &dir, source);
            if (moby->type->collision->burnable != 0)
                MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
                    moby, &g_arenaMolotovCocktail_mobyFlameConfig, 0.0f, 0, 0, 0, 1, &D_L03_00297438, 0);
            if (G_levelId == 3 && IsRunning(g_skillPointTempData.state) && result == 3)
                g_skillPointTempData.count++;
        }
    }
}
