/* ExplosiveTank_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 1160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes damage from the tank. When its health is gone the tank bursts, hurts
 * the mobys around it and starts the blast at its first size.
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

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern int G_levelId;
extern WorldGrid G_dynaGrid[];
extern const MATRIX4 g_identityMatrix;
extern const SOUND_ASSET_HANDLE D_L22_003BEE10;
extern const VEC3 D_L22_002B5FC0;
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
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *mtx, unsigned int id);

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

static __inline__ void RemoveFromGrid(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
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

static __inline__ void SetPosition(MATRIX4 *out, const MATRIX4 *in, const VEC4 *position)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = position->x;
    out->row[3].y = position->y;
    out->row[3].z = position->z;
    out->row[3].w = position->w;
}

int ExplosiveTank_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    TankParams *params;
    TankState *state;

    if (self->phase == 1 || self->phase == 2) {
        return 0;
    }
    params = self->params;
    state = self->state;
    state->health -= damage;
    if (state->health <= 0.0f) {
        Moby *hits[12];
        int count;
        int i;

        self->phase = 1;
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 0, 0);
        RemoveFromGrid(&G_dynaGrid[state->gridId], &state->gridEntry);
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0x928FC3D9);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003BEE10, 1.0f, 1.0f, 1, 1.0f, 0, 0);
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
                hitDamage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x928FC3D9, 0xE6EEF677, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                hitKind = ENEMYSTATS_GetAttackType__FUiUiUib(0x928FC3D9, 0xE6EEF677, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                hitType->hit(hits[i], hitDamage, hitKind,
                             ENEMYSTATS_GetAttackStrength__FUiUiUib(0x928FC3D9, 0xE6EEF677, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
                             &self->matrix.row[3], &direction, self);
                if (hits[i]->type->collision->flammable) {
                    MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(hits[i], &D_L22_002BA710, 0.0f, 0, 0, 0, 1, &G_mobyFlameDefaultEffect, 0);
                }
            }
        }
        {
            MATRIX4 mtx;
            Explosion *explosion;

            SetPosition(&mtx, &g_identityMatrix, &self->matrix.row[3]);
            explosion = params->explosion;
            ScaleMatrix(&explosion->matrix, &mtx, &D_L22_002B5FC0);
            VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&explosion->inverse, &explosion->matrix);
        }
        self->timer = 0.0f;
        return 3;
    }
    return 2;
}
