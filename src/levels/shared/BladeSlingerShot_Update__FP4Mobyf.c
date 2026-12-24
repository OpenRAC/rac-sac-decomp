/* BladeSlingerShot_Update__FP4Mobyf -- 884 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the shot of a blade slinger. When it hits something or gets too old it
 * damages what it hit, reports the result to its owner and ends in a splash.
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

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *self, float damage, int type, int strength, const VEC4 *point,
        const VEC4 *dir, Moby *source);     /* 0x20 */
} MobyType;

typedef struct BladeSlingerShotState {
    Moby *owner;                    /* 0x00 */
    char pad_04[4];
    VEC3 dir;                       /* 0x08 */
} BladeSlingerShotState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    BladeSlingerShotState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float time;                     /* 0x70 */
};

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14, 2 = a moby */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct SoundHandle SoundHandle;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern const VEC3 G_UpVector;
extern const SoundHandle D_L16_003B7548;
extern char D_L16_002B7528[];

extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
    float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a,
    int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack,
    unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack,
    unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack,
    unsigned int level, int replay);
extern void BoltThief_ModAccuracy__FP4MobyUib(Moby *moby, unsigned int attack, int hit);
extern void BladeSlingerShot_DrawBullet__FP4Moby(Moby *self);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c,
    int d);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(void *matrix, void *config);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SetVec4(VEC4 *out, const VEC3 *v, float w)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = w;
}

/* Reads a link to an object, or 0 when bit 0 of the object's flags is clear. */
static __inline__ void LoadLinked(Moby **out, Moby *const *link)
{
    *out = *link;
    if (!((*out)->flags & 1)) {
        *out = 0;
    }
}

void BladeSlingerShot_Update__FP4Mobyf(Moby *self, float dt)
{
    BladeSlingerShotState *state = self->state;
    CollSurfaceInfo info;
    VEC4 point;
    VEC4 dir;
    float hit;
    int expired;
    Moby *owner;

    self->time += dt;
    expired = self->time >= 2.0f;
    hit = 0.0f;
    LoadLinked(&owner, &state->owner);
    if (expired
        || MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hit,
            &info, &self->pos, &state->dir,
            MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 0.4f, 0x28, 0, owner, 0, 0)) {
        AddScaled((VEC3 *)&point, &self->pos, &state->dir, hit);
        point.w = 1.0f;
        if (!expired) {
            if (info.kind == 2 && info.moby->type->damage != 0) {
                MobyType *type;
                float damage;
                int attackType;
                int strength;

                SetVec4(&dir, &state->dir, 0.0f);
                type = info.moby->type;
                damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x0CAD4AF1, 0xC8E9A817, G_levelId,
                    GLOBALVARS_IsInReplayMode__Fv());
                attackType = ENEMYSTATS_GetAttackType__FUiUiUib(0x0CAD4AF1, 0xC8E9A817, G_levelId,
                    GLOBALVARS_IsInReplayMode__Fv());
                strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x0CAD4AF1, 0xC8E9A817,
                    G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                type->damage(info.moby, damage, attackType, strength, &point, &dir, self);
                if (owner != 0) {
                    if (info.moby == g_pActivePlayer->moby) {
                        BoltThief_ModAccuracy__FP4MobyUib(owner, 0, 1);
                    } else {
                        BoltThief_ModAccuracy__FP4MobyUib(owner, 0, 0);
                    }
                }
            }
        } else if (owner != 0) {
            BoltThief_ModAccuracy__FP4MobyUib(owner, 0, 0);
        }
        BladeSlingerShot_DrawBullet__FP4Moby(self);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B7548, 1.0f, 1.0f, 1,
            1.0f, 0, 0);
        AddScaled(&self->pos, (const VEC3 *)&point, &G_UpVector, -0.5f);
        GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(self, D_L16_002B7528);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        AddScaled(&self->pos, &self->pos, &state->dir,
            MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 0.4f);
        BladeSlingerShot_DrawBullet__FP4Moby(self);
    }
}
