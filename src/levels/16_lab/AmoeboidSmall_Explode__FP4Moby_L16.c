/* AmoeboidSmall_Explode__FP4Moby -- 784 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the small amoeboid up: when armed it hits the objects within a radius of 1 and
 * plays the explosion with its sound, goo, fire and help text, otherwise it only
 * leaves a goo splash. The object is destroyed in both cases.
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
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

struct Moby;
struct GooSplashConfig;
struct SOUND_ASSET_HANDLE;

typedef int (*HitFn)(struct Moby *moby, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, struct Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit; /* 0x20 */
    char pad_24[0xC];
    unsigned int id; /* 0x30 */
} MobyType;

typedef struct AmoeboidSmallParams {
    char pad_00[0x45];
    unsigned char explosive; /* 0x45 */
} AmoeboidSmallParams;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44[0x10];
    AmoeboidSmallParams *params; /* 0x54 */
} Moby;

extern int G_levelId;
extern const struct SOUND_ASSET_HANDLE D_L16_003B7520;
extern struct GooSplashConfig D_L16_002B7410;
extern struct GooSplashConfig D_L16_002B73F8;
extern const char D_L16_002B2BC8[];

#define SHOW_HELP(text, id) do { \
    HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
} while (0)

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC4 *position, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC4 *position);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char group, int loop);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(MATRIX4 *matrix, const struct GooSplashConfig *config);
extern void AmoeboidSmall_FireExplode__FP4Moby(Moby *self);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float AttackDamage(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int AttackType(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int AttackStrength(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

void AmoeboidSmall_Explode__FP4Moby(Moby *self)
{
    if (self->params->explosive) {
        Moby *mobys[12];
        VEC4 vec;
        int count;
        int i;

        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
            mobys, 12, &self->matrix.pos, 1.0f, 0x29, 1, 0xAE3E, 1);
        for (i = 0; i < count; i++) {
            Moby *moby = mobys[i];

            if (moby->type->id == 0xD1054DAD || moby->type->id == 0xFD30C5D1) {
                continue;
            }
            if (moby->type->hit != 0) {
                Subtract(&vec, &moby->matrix.pos, &self->matrix.pos);
                Normalize(&vec);
                mobys[i]->type->hit(mobys[i],
                    AttackDamage(0xFD30C5D1, 0xA8842807),
                    AttackType(0xFD30C5D1, 0xA8842807),
                    AttackStrength(0xFD30C5D1, 0xA8842807),
                    &self->matrix.pos, &vec, self);
            }
        }
        Copy3(&vec, &self->matrix.pos);
        vec.y += 0.4f;
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &vec);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B7520, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(&self->matrix, &D_L16_002B7410);
        AmoeboidSmall_FireExplode__FP4Moby(self);
        SHOW_HELP(D_L16_002B2BC8, -0x165);
    } else {
        GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(&self->matrix, &D_L16_002B73F8);
    }
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
