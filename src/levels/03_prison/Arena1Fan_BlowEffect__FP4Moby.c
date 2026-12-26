/* Arena1Fan_BlowEffect__FP4Moby -- 1044 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the air stream of the running prison arena fan: a cone of dust blown along the fan's
 * axis, a cloud of dust around the fan and two scrolling cylinders, whose colour fades in with
 * the speed of the blades.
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

typedef struct FanState {
    char pad_00[0x18];
    float speed;                    /* 0x18 */
    char pad_1C[0x2F4];
    float coneCount;                /* 0x310 */
    float sphereCount;              /* 0x314 */
} FanState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    FanState *state;                /* 0x58 */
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
    float innerRadius;               /* 0x0C */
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
extern int D_L03_00294988;
extern char D_L03_002D40E8[];
extern char D_L03_002D4120[];
extern Cylinder_Config D_L03_00294990;
extern Cylinder_Config D_L03_002949B8;
extern unsigned int g_a1_waterMat;
extern float floorf(float x);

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

static __inline__ void Negate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

/* Emits the whole particles of an accumulated count and keeps the fraction. */
static __inline__ void EmitConeDust(int system, const DUST_ConeEmitter *emitter, float *count, float rate)
{
    float minimum = emitter->unk_40;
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
    float minimum = 0.0f;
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

void Arena1Fan_BlowEffect__FP4Moby(Moby *self)
{
    FanState *state = self->state;
    VEC3 pos;
    float fade;

    CopyVector(&pos, &self->matrix.pos);
    {
        DUST_ConeEmitter emitter;

        CopyVector(&emitter.pos, &pos);
emitter.unk_38 = 10.0f;
        emitter.unk_34 = 2.0f;
        emitter.cosine = 0.998f;        emitter.config = D_L03_002D4120;
        emitter.unk_4C = 0;
        emitter.unk_40 = 0.0f;
        emitter.unk_44 = 0.0f;
        emitter.unk_48 = 0.0f;
        CopyVector(&emitter.matrix.row[0], &self->matrix.right);
        Negate(&emitter.matrix.row[1], &self->matrix.up);
        CopyVector(&emitter.matrix.row[2], &self->matrix.forward);
        EmitConeDust(D_L03_00294988, &emitter, &state->coneCount, 1.5f);
    }
    {
        DUST_SphereEmitter emitter;

        CopyVector(&emitter.pos, &pos);
emitter.radius = 6.75f;
        emitter.innerRadius = 2.0f;        emitter.scale = 1.0f;
        emitter.speed = 0.7f;
        emitter.config = D_L03_002D40E8;
        EmitSphereDust(D_L03_00294988, &emitter, &state->sphereCount, 0.125f);
    }
    fade = 1.0f;
    if (state->speed < 0.0825f) {
        fade = state->speed * 4.0f * 0.33f;
    }
    {
        VEC3 axis;
        Cylinder_Config config;

        CopyVector(&axis, &self->matrix.forward);
        config = D_L03_00294990;
        FadeColor(&config, fade);
        Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(g_a1_waterMat, &pos, &axis, &config, &G_UpVector);
        D_L03_00294990.scroll = config.scroll;
        config = D_L03_002949B8;
        FadeColor(&config, fade);
        Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(g_a1_waterMat, &pos, &axis, &config, &G_UpVector);
        D_L03_002949B8.scroll = config.scroll;
    }
}
