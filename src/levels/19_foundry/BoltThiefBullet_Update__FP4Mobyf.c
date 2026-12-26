/* BoltThiefBullet_Update__FP4Mobyf -- 1368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies a bullet of the bolt thief straight on while it spins. It bursts after two
 * seconds or on the first thing it hits, damages that and tells the thief whether
 * the player was hit.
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

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct AudioEventConfig {
    float field_00;                 /* 0x00 */
    float field_04;                 /* 0x04 */
    float field_08;                 /* 0x08 */
    float field_0C;                 /* 0x0C */
    unsigned int field_10;          /* 0x10 */
    unsigned char field_14;         /* 0x14 */
} AudioEventConfig;

typedef struct MobyType {
    char pad_00[0x20];
    void (*damage)(struct Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction,
                   struct Moby *source); /* 0x20 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    struct BoltThiefBulletState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct BoltThiefBulletState {
    Moby *owner;                    /* 0x00 */
    const void *definition;         /* 0x04 */
    VEC3 direction;                 /* 0x08 */
    VEC3 spinAxis;                  /* 0x14 */
} BoltThiefBulletState;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct SOUND_ASSET_HANDLE {
    int id;                         /* 0x00 */
} SOUND_ASSET_HANDLE;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern const AudioEventConfig D_L19_002B94C0;
extern const SOUND_ASSET_HANDLE D_L19_003BAFF8;
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
    float *distance, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *direction, float length, int mask, int a,
    const Moby *ignore, unsigned int b, unsigned int c);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern float sqrtf(float x);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int id, int flag);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void BoltThief_ModAccuracy__FP4MobyUib(Moby *thief, unsigned int attack, int hit);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int count);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float b, unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CreateAudioEvent(const AudioEventConfig *config, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(config->field_00, config->field_04, config->field_08, config->field_0C, pos,
                                       config->field_10, config->field_14);
}

static __inline__ void ScaleAdd(VEC3 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Makes the axes of a matrix perpendicular to each other and of unit length again. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Gives the moby that a link leads to, or 0 when the bit 1 of its flags is not set. */
static __inline__ void Follow(Moby **out, Moby *const *link)
{
    *out = *link;
    if (!((*out)->flags & 1))
        *out = 0;
}

void BoltThiefBullet_Update__FP4Mobyf(Moby *self, float dt)
{
    BoltThiefBulletState *state = self->state;
    int expired;
    float distance;
    Moby *owner;
    float speed;
    CollSurfaceInfo info;

    self->timer += dt;
    expired = self->timer >= 2.0f;
    distance = 0.0f;
    Follow(&owner, &state->owner);
    speed = MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 0.4f;
    if (expired
        || MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
               &distance, &info, (VEC3 *)&self->matrix.pos, &state->direction, speed, 0x28, 0, owner, 0, 0)) {
        VEC4 hit;

        ScaleAdd((VEC3 *)&hit, (VEC3 *)&self->matrix.pos, &state->direction, distance);
        hit.w = 1.0f;
        if (!expired) {
            if (info.kind == 2 && info.moby->type->damage != 0) {
                MobyType *type;
                VEC4 direction;
                float damage;
                int kind;
                int strength;

                Copy((VEC3 *)&direction, &state->direction);
                direction.w = 0.0f;
                type = info.moby->type;
                damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x0CAD4AF1, 0x307D451B, G_levelId,
                                                              GLOBALVARS_IsInReplayMode__Fv());
                kind = ENEMYSTATS_GetAttackType__FUiUiUib(0x0CAD4AF1, 0x307D451B, G_levelId,
                                                          GLOBALVARS_IsInReplayMode__Fv());
                strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x0CAD4AF1, 0x307D451B, G_levelId,
                                                                  GLOBALVARS_IsInReplayMode__Fv());
                type->damage(info.moby, damage, kind, strength, &hit, &direction, self);
                if (owner != 0) {
                    if (info.moby == g_pActivePlayer->moby)
                        BoltThief_ModAccuracy__FP4MobyUib(owner, 0, 1);
                    else
                        BoltThief_ModAccuracy__FP4MobyUib(owner, 0, 0);
                }
            }
        } else if (owner != 0) {
            BoltThief_ModAccuracy__FP4MobyUib(owner, 0, 0);
        }
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(15, (VEC3 *)&hit);
        CreateAudioEvent(&D_L19_002B94C0, (VEC3 *)&self->matrix.pos);
        BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(&self->matrix, 10);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BAFF8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        MATRIX3 rotation;

        AddScaled((VEC3 *)&self->matrix.pos, &state->direction, speed);
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &state->spinAxis, 0.2f);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
        Orthonormalize(&self->matrix);
    }
}
