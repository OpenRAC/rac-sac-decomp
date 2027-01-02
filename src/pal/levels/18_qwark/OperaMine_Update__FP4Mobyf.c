/* OperaMine_Update__FP4Mobyf -- 1016 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a mine of the opera stage: after a second it goes off with a sound, debris and a
 * row of sparks, hurts the player next to it, and is removed after three seconds.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct OperaMineState {
    float glow;                 /* 0x00 */
    unsigned char glowDone;     /* 0x04 */
    unsigned char exploded;     /* 0x05 */
} OperaMineState;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 up;                    /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    OperaMineState *state;      /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

typedef struct DEBRIS_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
    float floorHeight;          /* 0x0C */
    const void *params;         /* 0x10 */
} DEBRIS_SphereEmitter;

typedef struct SPARK_ConeEmitter {
    MATRIX43 matrix;            /* 0x00 */
    float radiusMin;            /* 0x30 */
    float radiusMax;            /* 0x34 */
    float angle;                /* 0x38 */
    float floorHeight;          /* 0x3C */
    const void *config;         /* 0x40 */
} SPARK_ConeEmitter;

/* Handle of a particle system. */
typedef struct ParticleSystem {
    int id;
} ParticleSystem;

extern ParticleSystem D_L18_00214280;
extern ParticleSystem D_L18_00214284;
extern ParticleSystem D_L18_00214288;
extern const char D_L18_0024CE00[];
extern const char D_L18_0024CE38[];
extern const char D_L18_0024CE60[];
extern VEC3 G_UpVector;
extern VEC3 G_BackVector;
extern VEC3 G_LeftVector;
extern PLAYER *g_pActivePlayer;

extern int rand(void);
extern float sqrtf(float x);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void EmitParticles__FiPC20DEBRIS_SphereEmitteriff(int system, const DEBRIS_SphereEmitter *emitter, int count, float time, float timeStep);
extern void EmitParticles__FiPC17SPARK_ConeEmitteriff(int system, const SPARK_ConeEmitter *emitter, int count, float time, float timeStep);
extern VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int enemy, unsigned int attack, const VEC3 *dir, const VEC3 *pos, Moby *source);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ VEC3 *Row(MATRIX43 *m, int i)
{
    return &m->row[i];
}

static __inline__ float DistanceSqXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void CopyXZ(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

/* Puts a point somewhere on a disc of half a meter around a position. */
static __inline__ void ScatterOnDisc(MATRIX43 *matrix, const VEC3 *pos)
{
    float halfWidth;

    Row(matrix, 3)->z = RandRange(-0.5f, 0.5f);
    halfWidth = sqrtf(0.25f - Row(matrix, 3)->z * Row(matrix, 3)->z);
    Row(matrix, 3)->x = RandRange(-halfWidth, halfWidth) + pos->x;
    Row(matrix, 3)->z += pos->z;
}

void OperaMine_Update__FP4Mobyf(Moby *self, float dt)
{
    OperaMineState *state = self->state;

    self->timer += 1.0f / 25.0f;
    if (self->timer >= 1.0f) {
        if (!state->exploded) {
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x5B6DDA01, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            state->exploded = 1;
        }
        state->glow += 1.0f / (0.5f * 25.0f);
        if (state->glow > 1.0f) {
            state->glow = 1.0f;
        }
        {
            DEBRIS_SphereEmitter debris;

            debris.params = D_L18_0024CE00;
            Copy(&debris.pos, &self->pos);
            debris.floorHeight = self->pos.y;
            EmitParticles__FiPC20DEBRIS_SphereEmitteriff(D_L18_00214280.id, &debris, 1, 0.0f, 1.0f);
        }
        {
            SPARK_ConeEmitter sparks;
            MATRIX43 *matrix = &sparks.matrix;
            unsigned int i;

            sparks.angle = 0.3f;
            sparks.radiusMax = 0.5f;
            sparks.radiusMin = 0.0f;
            sparks.floorHeight = self->pos.y;
            Copy(Row(matrix, 2), &G_UpVector);
            Copy(Row(matrix, 1), &G_BackVector);
            Copy(Row(matrix, 0), &G_LeftVector);
            CopyXZ(Row(matrix, 3), &self->pos);
            matrix->row[3].y = self->pos.y;
            sparks.config = D_L18_0024CE60;
            EmitParticles__FiPC17SPARK_ConeEmitteriff(D_L18_00214288.id, &sparks, 3, 0.0f, 0.0f);

            sparks.config = D_L18_0024CE38;
            for (i = 0; i < 5; i++) {
                ScatterOnDisc(matrix, &self->pos);
                EmitParticles__FiPC17SPARK_ConeEmitteriff(D_L18_00214284.id, &sparks, 1, 0.0f, 0.0f);
            }
        }
        if (state->glow >= 1.0f) {
            state->glow = 0.0f;
            state->glowDone = 1;
        }
        if (DistanceSqXZ(&self->pos, GAMETARGET_GetTargetPos__Fv()) <= 4.0f) {
            ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(g_pActivePlayer->moby, 0xFE9B485E, 0xFE9B485E, &self->up, &self->pos, self);
        }
    }
    if (self->timer >= 3.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
