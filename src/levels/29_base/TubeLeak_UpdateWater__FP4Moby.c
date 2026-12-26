/* TubeLeak_UpdateWater__FP4Moby -- 1064 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the water of a leaking tube running: loops its sound and emits the
 * streaks and rings of the jet, the sparks and the spray at both of its ends.
 * A closed leak only has its sound stopped.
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

typedef struct Tie {
    MATRIX4 matrix; /* 0x00 */
} Tie;

typedef struct TubeLeakParams {
    Tie *tie;     /* 0x00 */
    float radius; /* 0x04 */
    char pad_08[0x10];
    unsigned char large; /* 0x18 */
} TubeLeakParams;

typedef struct TubeLeakState {
    char pad_00[0x14];
    int sound; /* 0x14 */
    char pad_18[8];
    unsigned char closed; /* 0x20 */
} TubeLeakState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x14];
    TubeLeakParams *params; /* 0x54 */
    TubeLeakState *state;   /* 0x58 */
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

struct SOUND_ASSET_HANDLE;
struct WaterSpoutStreakConfig;
struct WaterSpoutQuadConfig;
struct SpriteFlatEmitParams;

extern const VEC3 G_UpVector;
extern int G_invalidSoundHandle;
extern unsigned int g_frameCount;
extern int D_L29_0027F868[];
extern int D_L29_0027F870[];
extern int D_L29_0027F878[];
extern int D_L29_0027F880[];
extern int D_L29_0027F888[];
extern unsigned char D_L29_0027F898;
extern char D_L29_0027F8A8[];
extern char D_L29_0027F8E0[];
extern const Range D_L29_002C2868;
extern const Range D_L29_002C2870;
extern const struct WaterSpoutStreakConfig D_L29_002C2878;
extern const struct WaterSpoutQuadConfig D_L29_002C28A0;
extern const struct WaterSpoutQuadConfig D_L29_002C28C0;
extern const char D_L29_002C28E0[];
extern const struct SpriteFlatEmitParams D_L29_002C2908;
extern const struct SOUND_ASSET_HANDLE D_L29_003C4F88;
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop,
    float distance, unsigned char c, int d);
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

static __inline__ void EmitSparks(const Moby *moby, float spread, float floorHeight, int large)
{
    SPARK_ConeEmitter cone;

    cone.config = D_L29_002C28E0;
    cone.floorHeight = floorHeight;
    cone.field_34 = 0.0f;
    cone.field_30 = 0.0f;
    cone.field_38 = spread;
    CopyVector(GetRow(&cone.matrix, 2), (const VEC3 *)&moby->matrix.row[2]);
    CopyVector(GetRow(&cone.matrix, 1), (const VEC3 *)&moby->matrix.row[1]);
    CopyVector(GetRow(&cone.matrix, 0), (const VEC3 *)&moby->matrix.row[0]);
    CopyVector(GetRow(&cone.matrix, 3), (const VEC3 *)&moby->matrix.row[3]);
    EmitParticles__FiPC17SPARK_ConeEmitteriff(D_L29_0027F878[large], &cone, 1, 0.0f, 0.0f);
}

void TubeLeak_UpdateWater__FP4Moby(Moby *moby)
{
    TubeLeakState *state = moby->state;
    TubeLeakParams *params = moby->params;

    if (state->closed) {
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            SOUND_StopPositionalSound__FUib(state->sound, 0);
            state->sound = G_invalidSoundHandle;
        }
    } else {
        WaterSpoutCirclesEmitter emitter;
        const struct WaterSpoutQuadConfig *quad;
        int large = params->large != 0;

        if (!SOUND_IsHandleValid__FUi(state->sound)) {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                moby, &D_L29_003C4F88, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        CopyVector(&emitter.pos, (const VEC3 *)&moby->matrix.row[3]);
        CopyVector(&emitter.end, (const VEC3 *)&params->tie->matrix.row[3]);
        emitter.field_30 = 0;
        emitter.speed = D_L29_0027F898 ? 6.0f : 1.0f;
        emitter.size = D_L29_002C2868;
        emitter.radius.min = params->radius - 1.0f;
        emitter.radius.max = params->radius + 1.0f;
        CopyVector(&emitter.dir, (const VEC3 *)&moby->matrix.row[2]);
        CopyVector(&emitter.endDir, &G_UpVector);
        WaterSpout_EmitStreak__FP24WaterSpoutCirclesEmitterPC22WaterSpoutStreakConfigUii(
            &emitter, &D_L29_002C2878, 2, D_L29_0027F868[large]);

        emitter.size = D_L29_002C2870;
        emitter.radius.min = emitter.radius.max = params->radius;
        if (D_L29_0027F898) {
            quad = &D_L29_002C28C0;
        } else {
            quad = &D_L29_002C28A0;
        }
        WaterSpout_EmitQuad__FP24WaterSpoutCirclesEmitterPC20WaterSpoutQuadConfigUii(
            &emitter, quad, 1, D_L29_0027F870[large]);

        if ((g_frameCount & 3) == 0) {
            float spread = 0.8f;

            EmitSparks(moby, spread, emitter.end.y, large);
        }
        {
            DUST_SphereEmitter dust;
            VEC4 pos;

            CopyVector(&dust.pos, &emitter.pos);
            dust.field_0C = 0.0f;
            dust.config = D_L29_0027F8E0;
            dust.field_18 = -1.0f;
            dust.field_14 = 1.0f;
            dust.field_10 = 0.5f;
            EmitParticles__FiPC18DUST_SphereEmitteriff(D_L29_0027F880[large], &dust, 1, 0.0f, 0.0f);

            CopyVector(&dust.pos, &emitter.end);
            dust.field_0C = 0.0f;
            dust.field_10 = 0.5f;
            dust.config = D_L29_0027F8A8;
            EmitParticles__FiPC18DUST_SphereEmitteriff(D_L29_0027F880[large], &dust, 1, 0.0f, 0.0f);

            if ((g_frameCount & 7) == 0) {
                pos.x = emitter.end.x;
                pos.y = emitter.end.y;
                pos.z = emitter.end.z;
                pos.w = 0.0f;
                SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(
                    D_L29_0027F888[large], &pos, &moby->matrix.row[2], &D_L29_002C2908);
            }
        }
    }
}
