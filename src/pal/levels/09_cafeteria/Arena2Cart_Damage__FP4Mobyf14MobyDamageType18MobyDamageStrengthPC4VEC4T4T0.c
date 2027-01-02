/* Arena2Cart_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 728 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Destroys the cart when it is hit: the food cart leaves an acid splash, the
 * other one throws its knives at the enemies around it.
 */

typedef unsigned int u32;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct {
    char pad_00[0x20];
    unsigned int hash; /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char category; /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[4];
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[2];
    unsigned char field_47; /* 0x47 */
    char pad_48[0xC];
    struct CartParams *params; /* 0x54 */
    char pad_58[0xC];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct {
    Moby *moby;
} MobyLink;

typedef struct CartParams {
    MobyLink knives[8]; /* 0x00 */
} CartParams;

typedef struct {
    char pad_00[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

typedef struct {
    int duration; /* 0x00 */
    int field_04; /* 0x04 */
    float field_08; /* 0x08 */
    float damage; /* 0x0C */
} AcidFoodSplashConfig;

extern int G_levelId;
extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L09_003D3760;
extern SOUND_ASSET_HANDLE D_L09_003D3768;

extern void *memset(void *dst, int value, u32 size);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);
extern void AcidFoodSplash_Spawn__FP7MATRIX4PC20AcidFoodSplashConfig(void *matrix, const AcidFoodSplashConfig *config);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float dist, unsigned char c, int d);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void Arena2CartKnives_SendFlying__FP4MobyPC4VEC3P4VEC3(Moby *knife, const VEC3 *from, VEC3 *target);
extern void Arena2Cart_Asplode__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Arena2Cart_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    CartParams *params;
    VEC3 from;

    if (source != 0 && source->type != 0 && (source->type->category & 0xF) == 0) {
        return 0;
    }
    params = self->params;
    if (source != 0 && LengthSquared(&source->pos) != 0.0f) {
        CopyVector(&from, &source->pos);
    } else {
        from.x = direction->x;
        from.y = direction->y;
        from.z = direction->z;
    }
    if (self->type->forms[self->form].hash == 0x779CEDBC) {
        AcidFoodSplashConfig config;
        AcidFoodSplashConfig setup;

        self->flags |= 0x30;
        memset(&setup, 0, sizeof(setup));
        setup.duration = 50;
        setup.field_04 = self->field_47;
        setup.field_08 = 0.5f;
        setup.damage = ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(
            0, G_levelId, GLOBALVARS_IsInReplayMode__Fv()) * (1.0f / 25.0f);
        config = setup;
        AcidFoodSplash_Spawn__FP7MATRIX4PC20AcidFoodSplashConfig(self, &config);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L09_003D3768, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    } else {
        Moby *targets[25];
        int count;
        int next = 0;
        unsigned int i;

        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L09_003D3760, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
            targets, 24, &self->pos, 10.0f, 0x29, 1, 2, 1);
        targets[count] = 0;
        for (i = 0; i < 8; i++) {
            if (params->knives[i].moby != 0) {
                if (targets[next] != 0 && targets[next] != g_pActivePlayer->moby) {
                    Arena2CartKnives_SendFlying__FP4MobyPC4VEC3P4VEC3(params->knives[i].moby, &from, &targets[next]->pos);
                } else {
                    Arena2CartKnives_SendFlying__FP4MobyPC4VEC3P4VEC3(params->knives[i].moby, &from, 0);
                }
                if (next++ >= count) {
                    next = 0;
                }
            }
        }
    }
    Arena2Cart_Asplode__FP4Moby(self);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    return 3;
}
