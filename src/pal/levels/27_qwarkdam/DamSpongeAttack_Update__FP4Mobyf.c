/* DamSpongeAttack_Update__FP4Mobyf -- 1648 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Grows the shock wave of a sponge attack, damages each enemy it reaches, throws
 * sparks and debris along its edge, and ends it with a ring of dust.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct DamSpongeAttackState {
    struct Moby *hits[8];                   /* 0x00 */
    unsigned int numHits;                   /* 0x20 */
} DamSpongeAttackState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    DamSpongeAttackState *state;            /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;

typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

typedef struct DEBRIS_PlaneEmitter {
    VEC3 center;                            /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    const MATRIX4 *matrix;                  /* 0x18 */
    float unk_1C;                           /* 0x1C */
    float unk_20;                           /* 0x20 */
    float height;                           /* 0x24 */
    const void *config;                     /* 0x28 */
} DEBRIS_PlaneEmitter;

typedef struct DUST_WaveEmitter {
    float drag0, drag1;                     /* 0x00 */
    float delay0, delay1;                   /* 0x08 */
    float lift0, lift1;                     /* 0x10 */
    float rise0, rise1;                     /* 0x18 */
    const void *config;                     /* 0x20 */
} DUST_WaveEmitter;

typedef struct ParticleSystem {
    int id;                                 /* 0x00 */
} ParticleSystem;

extern int g_ParticleTextureHandles[];
extern unsigned int g_frameCount;
extern const VEC3 G_UpVector;
extern const VEC3 g_zeroVec3;
extern ParticleSystem D_L27_0020BAB0;                  /* sparks */
extern int D_L27_0020BAB4;                  /* dust wave */
extern ParticleSystem D_L27_0020BAB8;                  /* debris */
extern GENPAR_UVColorRotVelGravConfig D_L27_0020BAC0;
extern const char D_L27_00242AC0[];
extern const char D_L27_00242AF8[];

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out,
    int max, const VEC4 *center, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *target, unsigned int enemy,
    unsigned int attack, VEC4 *direction, VEC4 *position, Moby *source);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(
    GENPAR_UVColorRotVelGravConfig *config, unsigned int material);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(
    int system, const GENPAR_UVColorRotVelGravConfig *config, const GENPAR_PointVolume *volume,
    const VEC3 *velocity, int count, float time, float timeStep);
extern void EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(int system, const DEBRIS_PlaneEmitter *emitter,
    int count, float start, float end);
extern void DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f(int system, unsigned int count,
    const DUST_WaveEmitter *emitter, const VEC4 *center, float radius);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

/* Grows from 0.1 to 8 units, slowly at both ends. */
static __inline__ float RadiusAt(float t)
{
    float square;

    if (t <= 0.0001f) {
        return 0.1f;
    }
    if (t >= 0.999f) {
        return 8.0f;
    }
    square = t * t;
    return (-2.0f * square * t + 3.0f * square) * (8.0f - 0.1f) + 0.1f;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetXYZ(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
    out->w = 0.0f;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

/* Compares the moby with one entry only, however many there are: the original reads the
 * same entry again on every pass. */
static __inline__ int WasHit(const DamSpongeAttackState *state, const Moby *moby, unsigned int entry)
{
    unsigned int i;
    int hit = 0;

    for (i = 0; i < state->numHits; i++) {
        if (moby == state->hits[entry]) {
            hit = 1;
            break;
        }
    }
    return hit;
}

/* Damages the enemies within the radius that have not been hit yet. */
static __inline__ void DamageTargets(Moby *self, DamSpongeAttackState *state, float radius)
{
    Moby *found[8];
    unsigned int numFound;
    unsigned int i;

    if (state->numHits >= 7) {
        return;
    }
    numFound = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        found, 8, &self->pos, radius, 0x29, 1, 0x22, 1);
    for (i = 0; i < numFound; i++) {
        Moby *moby = found[i];

        if (!WasHit(state, moby, i)) {
            state->hits[i] = moby;
            ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(moby, 0xC868F1FF, 0xC868F1FF, &self->up,
                &self->pos, self);
            state->numHits++;
            if (state->numHits >= 8) {
                break;
            }
        }
    }
}

static __inline__ void Rotate(float *x, float *z, const float *cosine, const float *sine)
{
    float c = *cosine;
    float s = *sine;
    float nextX = *x * c - *z * s;

    *z = *x * s + *z * c;
    *x = nextX;
}

/* True on one frame out of four. */
static __inline__ int IsFourthFrame(void)
{
    return (g_frameCount & 3) == 0;
}

void DamSpongeAttack_Update__FP4Mobyf(Moby *self, float dt)
{
    DamSpongeAttackState *state = self->state;
    float radius;
    unsigned int material;
    unsigned int count;

    self->timer += 1.0f / 25.0f;
    if (self->timer > 1.0f) {
        self->timer = 1.0f;
    }
    radius = RadiusAt(self->timer);

    DamageTargets(self, state, radius);
    {
        GENPAR_PointVolume volume;

        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x11, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 10, 0);
        GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L27_0020BAC0, material);

        count = (unsigned int)(radius * 3.0f);
        if (count != 0) {
            float x = 1.0f;
            float z = 0.0f;
            float angle = WrapAngle(1.0f / count * 6.2831855f);
            float cosine = cosf(angle);
            float sine = SinFromCos(angle, cosine);
            int throwDebris = IsFourthFrame();

            {
                unsigned int i;

                for (i = 0; i < count; i++) {
                    VEC3 velocity;

                    Copy(&volume.center, &self->pos);
                    Scale(&velocity, &G_UpVector, 0.35f);
                    volume.center.x += x * radius;
                    volume.center.z += z * radius;
                    GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(
                        D_L27_0020BAB0.id, &D_L27_0020BAC0, &volume, &velocity, 1, 0.0f, 0.0f);
                    if (throwDebris && (rand() & 3) != 0) {
                        MATRIX4 mtx;
                        DEBRIS_PlaneEmitter emitter;

                        CopyVec4(&mtx.pos, &self->pos);
                        CopyVec4(&mtx.right, &self->right);
                        Negate(&mtx.forward, &self->up);
                        CopyVec4(&mtx.up, &self->forward);
                        emitter.config = D_L27_00242AF8;
                        CopyVec3(&emitter.center, &volume.center);
                        emitter.height = self->pos.y;
                        SetXYZ(&emitter.velocity, g_zeroVec3.x, g_zeroVec3.y, g_zeroVec3.z);
                        emitter.matrix = &mtx;
                        emitter.unk_1C = 0.98f;
                        emitter.unk_20 = 0.99f;
                        EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L27_0020BAB8.id, &emitter, 1, 0.0f, 1.0f);
                    }
                    Rotate(&x, &z, &cosine, &sine);
                }
            }
        }

        if (self->timer >= 1.0f) {
            DUST_WaveEmitter emitter;

            emitter.drag0 = 0.99f;
            emitter.drag1 = 0.99f;
            emitter.delay0 = 0.0f;
            emitter.delay1 = 0.0f;
            emitter.lift0 = 1.0f / 25.0f * (1.0f / 25.0f);
            emitter.lift1 = 2.0f / 25.0f * (1.0f / 25.0f);
            emitter.rise0 = 0.05f;
            emitter.rise1 = 0.1f;
            emitter.config = D_L27_00242AC0;
            DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f(D_L27_0020BAB4, 50, &emitter, &self->pos, radius);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
