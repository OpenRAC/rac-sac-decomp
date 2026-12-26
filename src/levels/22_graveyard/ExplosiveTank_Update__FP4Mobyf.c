/* ExplosiveTank_Update__FP4Mobyf -- 1024 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the explosion of the tank: hurts the mobys around it, grows the blast
 * until it is large enough for the flame, and removes the tank after 10 seconds.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;

typedef int (*HitFn)(Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source);

typedef struct CollisionInfo {
    char pad_00[0x60];
    int flammable;             /* 0x60 */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;  /* 0x10 */
    char pad_14[0xC];
    HitFn hit;                 /* 0x20 */
} MobyType;

typedef struct Explosion {
    char pad_00[0x4];
    MATRIX4 matrix;            /* 0x04 */
    MATRIX4 inverse;           /* 0x44 */
} Explosion;

typedef struct TankParams {
    Explosion *explosion;      /* 0x00 */
} TankParams;

typedef struct TankState {
    float health;              /* 0x00 */
    char pad_04[0x4];
    unsigned short gridEntry;  /* 0x08 */
    char pad_0A[0x1];
    unsigned char gridId;      /* 0x0B */
    char pad_0C[0x4];
    unsigned int sound;        /* 0x10 */
} TankState;

struct Moby {
    MATRIX4 matrix;            /* 0x00 */
    MobyType *type;            /* 0x40 */
    char pad_44[0x2];
    unsigned char phase;       /* 0x46 */
    char pad_47[0xD];
    TankParams *params;        /* 0x54 */
    TankState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;               /* 0x70 */
    unsigned short drawFlags;  /* 0x74 */
};

extern int G_levelId;
extern const SOUND_ASSET_HANDLE D_L22_003BEE18;
extern const VEC3 D_L22_002B5FB0;
extern const MobyFlameConfig D_L22_002BA710;
extern const MobyFlameEffect G_mobyFlameDefaultEffect;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(Moby *moby, const MobyFlameConfig *config, float duration, unsigned int flags, PLAYER *player, int strength, int b, const MobyFlameEffect *effect, const VEC3 *offset);
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);
extern int SOUND_IsDone__FUi(unsigned int handle);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void ExplosiveTank_UpdateExplosionMushroom__FP4Moby(Moby *self);
extern void ExplosiveTank_UpdateExplosionFlame__FP4Moby(Moby *self);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void ScaleRow(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void ScaleMatrix(MATRIX4 *out, const MATRIX4 *in, const VEC3 *scale)
{
    ScaleRow(&out->row[0], &in->row[0], scale->x);
    ScaleRow(&out->row[1], &in->row[1], scale->y);
    ScaleRow(&out->row[2], &in->row[2], scale->z);
    CopyRow(&out->row[3], &in->row[3]);
}

void ExplosiveTank_Update__FP4Mobyf(Moby *self, float dt)
{
    TankParams *params = self->params;
    TankState *state = self->state;
    Moby *hits[12];
    int count;
    int i;

    if (self->phase == 0) {
        return;
    }
    if (self->phase == 1 && SOUND_IsDone__FUi(state->sound)) {
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003BEE18, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        self->phase = 2;
    }
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(hits, 12, (const VEC3 *)&self->matrix.row[3], 2.5f, 0x29, 1, 0xAE3E, 1);
    for (i = 0; i < count; i++) {
        if (hits[i] != self && hits[i]->type->hit != 0) {
            VEC4 direction;
            MobyType *hitType;
            float hitDamage;
            int hitKind;

            direction.w = 1.0f;
            Subtract(&direction, &hits[i]->matrix.row[3], &self->matrix.row[3]);
            Normalize(&direction);
            hitType = hits[i]->type;
            hitDamage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x928FC3D9, 0x09685856, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            hitKind = ENEMYSTATS_GetAttackType__FUiUiUib(0x928FC3D9, 0x09685856, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            hitType->hit(hits[i], hitDamage, hitKind,
                         ENEMYSTATS_GetAttackStrength__FUiUiUib(0x928FC3D9, 0x09685856, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
                         &self->matrix.row[3], &direction, self);
            if (hits[i]->type->collision->flammable) {
                MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(hits[i], &D_L22_002BA710, 0.0f, 0, 0, 0, 1, &G_mobyFlameDefaultEffect, 0);
            }
        }
    }
    if (params->explosion->matrix.row[2].x < 3.75f && params->explosion->matrix.row[2].z < 3.75f) {
        Explosion *explosion = params->explosion;

        ScaleMatrix(&explosion->matrix, &explosion->matrix, &D_L22_002B5FB0);
        VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&explosion->inverse, &explosion->matrix);
        ExplosiveTank_UpdateExplosionMushroom__FP4Moby(self);
    } else {
        ExplosiveTank_UpdateExplosionFlame__FP4Moby(self);
    }
    self->timer += dt;
    if (self->timer >= 10.0f) {
        MOBY_StopSound__FUi(state->sound);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
