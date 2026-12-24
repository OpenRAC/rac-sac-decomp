/* ArenaReaperSpike_Spawn__FP4MobyPC4VEC3T1f -- 944 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches a spike from a point next to its owner: orients it away from the owner, prepares
 * the parabola to the target, picks a random explosion delay and starts the flight sound.
 * The fourth components of the right and up axes are cleared twice, as the retail code does.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct RibbonGroup {
    char pad_00[0x1C];
} RibbonGroup;

typedef struct ParabolaConfig {
    char pad_00[0x4C];
} ParabolaConfig;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    int unk_40;
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[2];
    void *object; /* 0x48 */
    char pad_4C[0xC];
    struct ArenaReaperSpikeContent *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
    char pad_68[8];
    float timer; /* 0x70 */
} Moby;

typedef struct ArenaReaperSpikeContent {
    Moby *owner;        /* 0x00 */
    const void *vtable; /* 0x04 */
    float angularSpeed; /* 0x08 */
    float angle;        /* 0x0C */
    ParabolaConfig parabola; /* 0x10 */
    float time;              /* 0x5C */
    float floorY;            /* 0x60 */
    float explodeDelay;      /* 0x64 */
    RibbonGroup ribbonX;     /* 0x68 */
    RibbonGroup ribbonY;     /* 0x84 */
    unsigned int sound;      /* 0xA0 */
} ArenaReaperSpikeContent;

extern const VEC3 G_UpVector;
extern SoundHandle D_L03_003D7718[];

extern float sqrtf(float x);
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int flag);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern int MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(ParabolaConfig *config, const VEC3 *from, const VEC3 *to, float speed, float gravity);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ unsigned char TryNormalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

static __inline__ void SetPosition(MATRIX4 *m, const VEC3 *pos)
{
    m->pos.x = pos->x;
    m->pos.y = pos->y;
    m->pos.z = pos->z;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * 4.65661287e-10f);
}

Moby *ArenaReaperSpike_Spawn__FP4MobyPC4VEC3T1f(Moby *owner, const VEC3 *pos, const VEC3 *target, float delay)
{
    MATRIX4 matrix;
    Moby *moby;

    Subtract(&matrix.forward, pos, &owner->matrix.pos);
    if (!TryNormalize(&matrix.forward))
        return 0;
    BuildBasis(&matrix, &G_UpVector);
    SetPosition(&matrix, pos);
    SetAffine(&matrix);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x2E301603, 0x2E301603, &matrix, 0);
    if (moby != 0) {
        ArenaReaperSpikeContent *content = moby->state;

        content->owner = owner;
        MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(&content->parabola, pos, target, MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * 8.0f, -4.8f);
        content->explodeDelay = RandomRange(delay - 0.75f, delay + 0.75f);
        if (content->explodeDelay < 0.0f)
            content->explodeDelay = 0.0f;
        content->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, D_L03_003D7718, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    return moby;
}
