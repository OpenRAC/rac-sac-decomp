/* DamLeak_UpdateWater__FP4Moby -- 1380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the water of a leak in the dam running: loops its two sounds and emits
 * the streaks and rings of the jet, the sparks at the wall and the dust and spray
 * at both of its ends. A paused leak only has its sounds stopped.
 * The spark emitter has a block of its own inside the test: it lives only there,
 * and the dust emitter takes its place on the stack afterwards.
 *
 * Adapted from rac-sac-decomp src/levels/29_base/TubeLeak_UpdateWater__FP4Moby.c.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4]; /* 0x00 */
} MATRIX4;

typedef struct DamLeakParams {
    struct Moby *target; /* 0x00 */
    float radius;        /* 0x04 */
    char pad_08[4];
    unsigned char large; /* 0x0C */
} DamLeakParams;

typedef struct DamLeakState {
    char pad_00[0x1C];
    int sound;     /* 0x1C */
    int loopSound; /* 0x20 */
    char pad_24[1];
    unsigned char paused; /* 0x25 */
} DamLeakState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x14];
    DamLeakParams *params; /* 0x54 */
    DamLeakState *state;   /* 0x58 */
} Moby;

typedef struct Range {
    float min; /* 0x00 */
    float max; /* 0x04 */
} Range;

typedef struct WaterSpoutCirclesEmitter {
    VEC3 pos;     /* 0x00 */
    VEC3 dir;     /* 0x0C */
    VEC3 end;     /* 0x18 */
    VEC3 endDir;  /* 0x24 */
    int field_30; /* 0x30 */
    float speed;  /* 0x34 */
    Range size;   /* 0x38 */
    Range radius; /* 0x40 */
} WaterSpoutCirclesEmitter;

typedef struct MATRIX43 {
    VEC3 row[4]; /* 0x00 */
} MATRIX43;

typedef struct SPARK_ConeEmitter {
    MATRIX43 matrix;    /* 0x00 */
    float field_30;     /* 0x30 */
    float field_34;     /* 0x34 */
    float field_38;     /* 0x38 */
    float floorHeight;  /* 0x3C */
    const void *config; /* 0x40 */
} SPARK_ConeEmitter;

typedef struct DUST_SphereEmitter {
    VEC3 pos;           /* 0x00 */
    float field_0C;     /* 0x0C */
    float field_10;     /* 0x10 */
    float field_14;     /* 0x14 */
    float field_18;     /* 0x18 */
    const void *config; /* 0x1C */
} DUST_SphereEmitter;

typedef struct GENPAR_SphereVolume {
    VEC3 center;       /* 0x00 */
    float radius;      /* 0x0C */
    float maxRadius;   /* 0x10 */
    float radiusScale; /* 0x14 */
} GENPAR_SphereVolume;

typedef struct GENPAR_DamSprayConfig GENPAR_DamSprayConfig;

typedef struct DamSprayEmitter {
    const GENPAR_DamSprayConfig *config; /* 0x00 */
    const GENPAR_SphereVolume *volume;   /* 0x04 */
    const VEC3 *velocity;                /* 0x08 */
} DamSprayEmitter;

struct WaterSpoutStreakConfig;
struct WaterSpoutQuadConfig;
struct SpriteFlatEmitParams;

extern const VEC3 G_UpVector;
extern const VEC3 G_ZeroVector;
extern int G_invalidSoundHandle;
extern unsigned int g_frameCount;
extern int D_L27_0020B8D8[];
extern int D_L27_0020B8E0[];
extern int D_L27_0020B8E8[];
extern int D_L27_0020B8F0[];
extern int D_L27_0020B8F8[];
extern int D_L27_0020B900[];
extern int D_L27_0020B908[];
extern unsigned char D_L27_0020B928;
extern char D_L27_0020B930[];
extern char D_L27_0020B968[];
extern const GENPAR_DamSprayConfig D_L27_0020B9F8;
extern const Range D_L27_002428B0;
extern const Range D_L27_002428B8;
extern const struct WaterSpoutStreakConfig D_L27_002428C0;
extern const struct WaterSpoutQuadConfig D_L27_002428E8;
extern const struct WaterSpoutQuadConfig D_L27_00242908;
extern const char D_L27_00242928[];
extern const struct SpriteFlatEmitParams D_L27_00242950;
extern const struct SpriteFlatEmitParams D_L27_00242998;
extern Moby *DamStampede_GetActive__Fv(void);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void GENPAR_DamSprayEmit__FiPC21GENPAR_DamSprayConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system, const GENPAR_DamSprayConfig *config,
    const GENPAR_SphereVolume *volume, const VEC3 *velocity, int count, float time, float timeStep);
extern void WaterSpout_EmitStreak__FP24WaterSpoutCirclesEmitterPC22WaterSpoutStreakConfigUii(
    WaterSpoutCirclesEmitter *emitter, const struct WaterSpoutStreakConfig *config,
    unsigned int count, int layer);
extern void WaterSpout_EmitQuad__FP24WaterSpoutCirclesEmitterPC20WaterSpoutQuadConfigUii(
    WaterSpoutCirclesEmitter *emitter, const struct WaterSpoutQuadConfig *config,
    unsigned int count, int layer);
extern void EmitParticles__FiPC17SPARK_ConeEmitteriff(int layer, const SPARK_ConeEmitter *emitter,
                                                     int count, float a, float b);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int layer, const DUST_SphereEmitter *emitter,
                                                      int count, float a, float b);
extern void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(
    int layer, const VEC4 *pos, const VEC4 *normal, const struct SpriteFlatEmitParams *params);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ VEC3 *GetRow(MATRIX43 *m, int row)
{
    return &m->row[row];
}

static __inline__ void StopSound(int *handle)
{
    if (SOUND_IsHandleValid__FUi(*handle)) {
        SOUND_StopPositionalSound__FUib(*handle, 0);
        *handle = G_invalidSoundHandle;
    }
}

static __inline__ void EmitSpray(int layer, const DamSprayEmitter *emitter, int count, float time, float timeStep)
{
    GENPAR_DamSprayEmit__FiPC21GENPAR_DamSprayConfigPC19GENPAR_SphereVolumePC4VEC3iff(
        layer, emitter->config, emitter->volume, emitter->velocity, count, time, timeStep);
}

void DamLeak_UpdateWater__FP4Moby(Moby *moby)
{
    DamLeakState *state = moby->state;
    DamLeakParams *params = moby->params;

    if (state->paused) {
        StopSound(&state->sound);
        StopSound(&state->loopSound);
    } else {
        WaterSpoutCirclesEmitter emitter;
        const struct WaterSpoutQuadConfig *quad;
        int large = params->large != 0;

        if (!SOUND_IsHandleValid__FUi(state->sound)) {
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
                0x6DBE0EA3, 0x8535F4AD, (const VEC3 *)&moby->matrix.row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        if (!SOUND_IsHandleValid__FUi(state->loopSound)) {
            state->loopSound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
                0x6DBE0EA3, 0x74AF475B, (const VEC3 *)&moby->matrix.row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        CopyVector(&emitter.pos, (const VEC3 *)&moby->matrix.row[3]);
        CopyVector(&emitter.end, (const VEC3 *)&params->target->matrix.row[3]);
        emitter.field_30 = 0;
        emitter.speed = D_L27_0020B928 ? 6.0f : 1.0f;
        emitter.size = D_L27_002428B0;
        emitter.radius.min = params->radius - 2.5f;
        emitter.radius.max = params->radius + 2.5f;
        CopyVector(&emitter.dir, (const VEC3 *)&moby->matrix.row[2]);
        CopyVector(&emitter.endDir, &G_UpVector);
        WaterSpout_EmitStreak__FP24WaterSpoutCirclesEmitterPC22WaterSpoutStreakConfigUii(
            &emitter, &D_L27_002428C0, 2, D_L27_0020B8D8[large]);

        emitter.size = D_L27_002428B8;
        emitter.radius.min = emitter.radius.max = params->radius;
        if (D_L27_0020B928) {
            quad = &D_L27_00242908;
        } else {
            quad = &D_L27_002428E8;
        }
        WaterSpout_EmitQuad__FP24WaterSpoutCirclesEmitterPC20WaterSpoutQuadConfigUii(
            &emitter, quad, 1, D_L27_0020B8E0[large]);

        if ((g_frameCount & 3) == 0) {
            {
                SPARK_ConeEmitter cone;

                cone.config = D_L27_00242928;
                cone.floorHeight = emitter.end.y;
                cone.field_34 = 0.0f;
                cone.field_30 = 0.0f;
                cone.field_38 = 0.8f;
                CopyVector(GetRow(&cone.matrix, 2), (const VEC3 *)&moby->matrix.row[2]);
                CopyVector(GetRow(&cone.matrix, 1), (const VEC3 *)&moby->matrix.row[1]);
                CopyVector(GetRow(&cone.matrix, 0), (const VEC3 *)&moby->matrix.row[0]);
                CopyVector(GetRow(&cone.matrix, 3), (const VEC3 *)&moby->matrix.row[3]);
                EmitParticles__FiPC17SPARK_ConeEmitteriff(D_L27_0020B8E8[large], &cone, 1, 0.0f, 0.0f);
            }
        }
        {
            DUST_SphereEmitter dust;
            GENPAR_SphereVolume volume;
            DamSprayEmitter spray;
            VEC4 pos;

            CopyVector(&dust.pos, &emitter.pos);
            dust.field_0C = 0.0f;
            dust.config = D_L27_0020B968;
            dust.field_18 = -1.0f;
            dust.field_10 = 1.0f;
            dust.field_14 = 1.0f;
            EmitParticles__FiPC18DUST_SphereEmitteriff(D_L27_0020B8F0[large], &dust, 1, 0.0f, 0.0f);

            if (params->large && DamStampede_GetActive__Fv() != 0) {
                return;
            }
            CopyVector(&dust.pos, &emitter.end);
            dust.config = D_L27_0020B930;
            dust.field_0C = 2.0f;
            dust.field_10 = 3.0f;
            EmitParticles__FiPC18DUST_SphereEmitteriff(D_L27_0020B8F0[large], &dust, 1, 0.0f, 0.0f);

            CopyVector(&volume.center, &emitter.end);
            volume.radius = 0.5f;
            volume.maxRadius = 1.5f;
            volume.radiusScale = (1.5f - 0.5f) / 2147483648.0f;
            spray.config = &D_L27_0020B9F8;
            spray.volume = &volume;
            spray.velocity = &G_ZeroVector;
            EmitSpray(D_L27_0020B908[large], &spray, 1, 0.0f, 0.0f);

            if ((g_frameCount & 7) == 0) {
                pos.x = emitter.end.x;
                pos.y = emitter.end.y;
                pos.z = emitter.end.z;
                pos.w = 0.0f;
                SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(
                    D_L27_0020B8F8[large], &pos, &moby->matrix.row[2], &D_L27_00242950);
                SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(
                    D_L27_0020B900[large], &pos, &moby->matrix.row[2], &D_L27_00242998);
            }
        }
    }
}
