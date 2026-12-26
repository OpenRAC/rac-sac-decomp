/* PostAnimCallback__16ContagiousChargeP4Moby -- 1648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the lightning between a charged moby and its next victim. On the first
 * frame it also damages and shocks the victim and passes the charge on to it.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct DamageInfo {
    int type;                       /* 0x00 */
    float value;                    /* 0x04 */
    int damageType;                 /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct ContagiousChargeConfig {
    int field_00;                   /* 0x00 */
    unsigned int duration;          /* 0x04 */
} ContagiousChargeConfig;

typedef struct ContagiousCharge {
    char pad_00[0xC];
    const ContagiousChargeConfig *config; /* 0x0C */
    Moby *target;                   /* 0x10 */
    Moby *source;                   /* 0x14 */
    unsigned int timer;             /* 0x18 */
    unsigned int jumps;             /* 0x1C */
} ContagiousCharge;

typedef struct LightningTreeConfig {
    unsigned int minTime;           /* 0x00 */
    unsigned int maxTime;           /* 0x04 */
    MATRIX4 matrix;                 /* 0x08 */
    char pad_48[0x8];
    float unk_50;                   /* 0x50 */
    float unk_54;                   /* 0x54 */
    char pad_58[0x20];
} LightningTreeConfig;

typedef struct Particle {
    float time;                     /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    const void *config;             /* 0x10 */
} Particle;

struct PLAYER;
struct MobyShockedConfig;

extern DamageInfo g_weaponstats_damageInfo[];
extern struct PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const struct MobyShockedConfig D_L01_002AE9E0;
extern int D_L01_0026CC4C;          /* particle system */
extern const char D_L01_0026CC50[]; /* its settings */
extern LightningTreeConfig g_ccLTConfig_wmat;
extern LightningTreeConfig g_ccLTConfig2;

extern float sqrtf(float x);
extern void ContagiousCharge_Spawn__FP4MobyPC22ContagiousChargeConfigUiT0(Moby *moby, const ContagiousChargeConfig *config, unsigned int jumps, Moby *source);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *direction, Moby *source);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(Moby *moby, const struct MobyShockedConfig *config, float damage, unsigned int duration, struct PLAYER *player, int strength, Moby *source, int sound);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(Moby *moby, const LightningTreeConfig *config);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* Normalizes a vector unless it is too short; returns whether it did. */
static __inline__ unsigned char SafeNormalize(VEC3 *out, const VEC3 *in)
{
    float length = in->x * in->x + in->y * in->y + in->z * in->z;

    if (length < 9.5367431640625e-07f)
        return 0;
    length = sqrtf(length);
    Scale(out, 1.0f / length, in);
    return 1;
}

/* Builds the other two axes of a matrix from its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ const DamageInfo *GetDamageInfo(int index)
{
    return &g_weaponstats_damageInfo[index];
}

static __inline__ void EmitFlash(const VEC3 *pos, const void *config)
{
    int count;
    Particle *particle = PAR_Emit__FPiii(&count, D_L01_0026CC4C, 1);

    if (count) {
        particle->time = 1.0f;
        particle->pos = *pos;
        particle->config = config;
    }
}

void PostAnimCallback__16ContagiousChargeP4Moby(ContagiousCharge *self, Moby *moby)
{
    VEC3 direction;
    VEC3 start;
    float distance;
    float fullScale;
    float scale;

    if (self->target == 0 || (self->target->flags & 0x40F) != 1)
        return;
    if (self->timer > self->config->duration)
        return;

    if (self->timer == self->config->duration) {
        const DamageInfo *info;
        const DamageInfo *shockInfo;

        ContagiousCharge_Spawn__FP4MobyPC22ContagiousChargeConfigUiT0(self->target, self->config, self->jumps - 1, self->source);
        Subtract(&direction, &self->target->pos, &moby->pos);
        info = GetDamageInfo(272);
        MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
            self->target, info->value * (float)self->jumps / 3.0f, info->damageType, info->strength,
            &moby->pos, &direction, moby);
        shockInfo = GetDamageInfo(280);
        MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
            self->target, &D_L01_002AE9E0, shockInfo->value, 16, g_pActivePlayer, shockInfo->strength, self->source, 1);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(43, &self->target->pos);
    }

    Subtract(&direction, &self->target->pos, &moby->pos);
    distance = Length(&direction);
    if (!SafeNormalize(&direction, &direction))
        return;

    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &start, 0, 0);
    EmitFlash(&start, D_L01_0026CC50);
    g_ccLTConfig_wmat = g_ccLTConfig2;
    Copy3(&g_ccLTConfig_wmat.matrix.forward, &direction);
    BuildBasis(&g_ccLTConfig_wmat.matrix, &G_UpVector);
    Copy3(&g_ccLTConfig_wmat.matrix.pos, &start);
    fullScale = distance / 3.5f;
    scale = (((float)self->config->duration - (float)self->timer) * fullScale + fullScale) / (float)self->config->duration;
    g_ccLTConfig_wmat.unk_50 *= scale;
    g_ccLTConfig_wmat.unk_54 *= scale;
    LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(moby, &g_ccLTConfig_wmat);
}
