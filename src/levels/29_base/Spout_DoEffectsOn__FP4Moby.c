/* Spout_DoEffectsOn__FP4Moby -- 948 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the effects of an active water spout: dust in a cone above it and in a
 * ball around it, and two textured water cylinders that fade in with the timer.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/DamSpout_DoEffectsOn__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct SpoutParams {
    char pad_00[8];
    float duration;                 /* 0x08 */
} SpoutParams;

typedef struct SpoutState {
    float coneCount;                /* 0x00 */
    float sphereCount;              /* 0x04 */
} SpoutState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    SpoutParams *params;         /* 0x54 */
    SpoutState *state;           /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct DUST_ConeEmitter {
    MATRIX3 matrix;                 /* 0x00 */
    VEC3 pos;                       /* 0x24 */
    float cosine;                   /* 0x30 */
    float unk_34;                   /* 0x34 */
    float unk_38;                   /* 0x38 */
    const void *config;             /* 0x3C */
    float unk_40;                   /* 0x40 */
    float unk_44;                   /* 0x44 */
    float unk_48;                   /* 0x48 */
    int unk_4C;                     /* 0x4C */
} DUST_ConeEmitter;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                       /* 0x00 */
    float minCount;                 /* 0x0C */
    float radius;                   /* 0x10 */
    float speed;                    /* 0x14 */
    float scale;                    /* 0x18 */
    const void *config;             /* 0x1C */
} DUST_SphereEmitter;

typedef struct Cylinder_Config {
    float unk_00[7];                /* 0x00 */
    int scroll;                     /* 0x1C */
    unsigned int color;             /* 0x20 */
    unsigned int startColor;        /* 0x24 */
} Cylinder_Config;

extern const VEC3 G_UpVector;
extern int D_L29_0027F704;
extern char D_L29_002C1F40[];
extern char D_L29_002C1F78[];
extern Cylinder_Config D_L29_0027F708;
extern Cylinder_Config D_L29_0027F730;
extern unsigned int g_spout_waterMat;

extern float floorf(float x);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count,
                                                     float time, float timeStep);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count,
                                                       float time, float timeStep);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(unsigned int material, const VEC3 *pos, const VEC3 *axis,
                                                          Cylinder_Config *config, const VEC3 *up);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Emits the whole particles of an accumulated count and keeps the fraction. */
static __inline__ void EmitConeDust(int system, const DUST_ConeEmitter *emitter, float *count, float rate)
{
    float minimum = 0.0f;
    float start = *count;
    float total = start + rate;
    float step = 1.0f / rate;
    float whole = floorf(total);

    if (whole > minimum) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)whole, (1.0f - start) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

static __inline__ void EmitSphereDust(int system, const DUST_SphereEmitter *emitter, float *count, float rate)
{
    float minimum = emitter->minCount;
    float start = *count;
    float total = start + rate;
    float step = 1.0f / rate;
    float whole = floorf(total);

    if (whole > minimum) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)whole, (1.0f - start) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

/* Blends the colour of a cylinder between its start and its full colour. */
static __inline__ void FadeColor(Cylinder_Config *config, float fade)
{
    config->color = COLOR_Lerp__FUiUif(config->startColor, config->color, fade);
}

void Spout_DoEffectsOn__FP4Moby(Moby *self)
{
    SpoutState *state = self->state;
    SpoutParams *params = self->params;
    VEC3 pos;
    float fade;

    CopyVector(&pos, &self->matrix.pos);
    {
        DUST_ConeEmitter emitter;

        CopyVector(&emitter.pos, &pos);
        emitter.cosine = 0.998f;
        emitter.unk_38 = 0.0f;
        emitter.unk_34 = 0.0f;
        emitter.config = D_L29_002C1F78;
        emitter.unk_4C = 0;
        emitter.unk_40 = 0.0f;
        emitter.unk_44 = 0.0f;
        emitter.unk_48 = 0.0f;
        VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&emitter.matrix, &self->matrix);
        EmitConeDust(D_L29_0027F704, &emitter, &state->coneCount, 1.5f);
    }
    {
        DUST_SphereEmitter emitter;

        CopyVector(&emitter.pos, &pos);
        emitter.minCount = 0.0f;
        emitter.radius = 1.75f;
        emitter.scale = 1.0f;
        emitter.speed = 0.7f;
        emitter.config = D_L29_002C1F40;
        EmitSphereDust(D_L29_0027F704, &emitter, &state->sphereCount, 0.2f);
    }
    fade = 1.0f;
    if (self->timer < params->duration * 0.33f) {
        fade = self->timer / params->duration * 0.33f;
    }
    {
        VEC3 axis;
        Cylinder_Config config;

        CopyVector(&axis, &self->matrix.up);
        config = D_L29_0027F708;
        FadeColor(&config, fade);
        Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(g_spout_waterMat, &pos, &axis, &config, &G_UpVector);
        D_L29_0027F708.scroll = config.scroll;
        config = D_L29_0027F730;
        FadeColor(&config, fade);
        Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(g_spout_waterMat, &pos, &axis, &config, &G_UpVector);
        D_L29_0027F730.scroll = config.scroll;
    }
}
