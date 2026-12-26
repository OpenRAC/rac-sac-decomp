/* UpdateBallEffects__18StaticMidge_Static -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the sparks, in a random tint, and the glow of the ball of static that
 * the midge charges.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SparkConfig {
    char pad_00[0x24];
    unsigned int color;         /* 0x24 */
} SparkConfig;

typedef struct SPARK_SphereSectionEmitter {
    VEC3 pos;                   /* 0x00 */
    float radius;               /* 0x0C */
    float field_10;             /* 0x10 */
    float minHeight;            /* 0x14 */
    float maxHeight;            /* 0x18 */
    float field_1C;             /* 0x1C */
    const SparkConfig *config;  /* 0x20 */
} SPARK_SphereSectionEmitter;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
} DUST_SphereEmitter;

typedef struct StaticMidge_Static {
    char pad_00[0x1C];
    VEC3 ballPos;               /* 0x1C */
    char pad_28[0x10];
    float emission;             /* 0x38 */
} StaticMidge_Static;

extern int D_L19_00278C04;                  /* spark particle system */
extern int D_L19_00278C0C;                  /* glow particle system */
extern DUST_SphereEmitter D_L19_00278C10;   /* glow emitter */
extern SparkConfig D_L19_00278C30;

extern int rand(void);
extern float floorf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(int system, const SPARK_SphereSectionEmitter *emitter, int count, float first, float step);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float first, float step);

/* Emits the whole particles that are due and keeps the fraction. */
static __inline__ void EmitAtRate(int system, const DUST_SphereEmitter *emitter, float *emission, float rate)
{
    float before = *emission;
    float step = 1.0f / rate;
    float total = before + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - before) * step, step);
        *emission = total - count;
    } else {
        *emission = total;
    }
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void UpdateBallEffects__18StaticMidge_Static(StaticMidge_Static *self)
{
    SPARK_SphereSectionEmitter sparks;

    D_L19_00278C30.color = COLOR_Lerp__FUiUif(0x99FF9955, 0xFFFFFFFF, (float)rand() * 4.656612873077393e-10f);
    sparks.config = &D_L19_00278C30;
    CopyVec(&sparks.pos, &self->ballPos);
    sparks.radius = 0.0f;
    sparks.minHeight = -1.0f;
    sparks.maxHeight = 1.0f;
    sparks.field_1C = -30.0f;
    sparks.field_10 = 0.0f;
    EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(D_L19_00278C04, &sparks, 2, 0.0f, 0.0f);

    CopyVec(&D_L19_00278C10.pos, &self->ballPos);
    EmitAtRate(D_L19_00278C0C, &D_L19_00278C10, &self->emission, 0.5f);
}
