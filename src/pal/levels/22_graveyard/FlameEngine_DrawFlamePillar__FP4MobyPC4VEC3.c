/* FlameEngine_DrawFlamePillar__FP4MobyPC4VEC3 -- 720 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the two layers of dust particles that make up one flame pillar, in a
 * narrow cone along the engine's up axis.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    char pad_00[0x38];
} DUST_Config;

typedef struct DUST_ConeEmitter {
    VEC3 right;                  /* 0x00 */
    VEC3 up;                     /* 0x0C */
    VEC3 forward;                /* 0x18 */
    VEC3 pos;                    /* 0x24 */
    float cosAngle;              /* 0x30 */
    float unk_34;                /* 0x34 */
    float unk_38;                /* 0x38 */
    const DUST_Config *config;   /* 0x3C */
    VEC3 velocity;               /* 0x40 */
    float unk_4C;                /* 0x4C */
} DUST_ConeEmitter;

typedef struct {
    char pad_00[0xC];
    float time0;                 /* 0x0C */
    float time1;                 /* 0x10 */
    char pad_14[8];
    DUST_Config config0;         /* 0x1C */
    DUST_Config config1;         /* 0x54 */
} FlameEngineState;

typedef struct {
    MATRIX4 matrix;              /* 0x00 */
    char pad_40[0x18];
    FlameEngineState *state;     /* 0x58 */
} Moby;

extern const VEC3 G_ZeroVector;
extern int D_L22_0027C3EC;

extern float floorf(float x);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float first, float step);

static __inline__ void EmitCone(int system, const DUST_ConeEmitter *emitter, float *start, float step)
{
    float minimum = emitter->unk_34;
    float rate = 1.0f / step;
    float old = *start;
    float time = old + step;
    float count = floorf(time);

    if (count > minimum) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - old) * rate, rate);
        *start = time - count;
    } else {
        *start = time;
    }
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void NegateVector(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

void FlameEngine_DrawFlamePillar__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos)
{
    FlameEngineState *state = self->state;
    DUST_ConeEmitter emitter0;
    DUST_ConeEmitter emitter1;

    CopyVector(&emitter0.forward, (const VEC3 *)&self->matrix.row[1]);
    CopyVector(&emitter0.right, (const VEC3 *)&self->matrix.row[0]);
    NegateVector(&emitter0.up, (const VEC3 *)&self->matrix.row[1]);
    CopyVector(&emitter0.pos, pos);
    CopyVector(&emitter0.velocity, &G_ZeroVector);
    emitter0.cosAngle = 0.9659258f;
    emitter0.unk_34 = 0.0f;
    emitter0.unk_38 = 0.0f;
    emitter0.config = &state->config0;
    emitter0.unk_4C = 0.0f;
    EmitCone(D_L22_0027C3EC, &emitter0, &state->time0, 60.0f * (1.0f / 50.0f));
    CopyVector(&emitter1.forward, (const VEC3 *)&self->matrix.row[1]);
    CopyVector(&emitter1.right, (const VEC3 *)&self->matrix.row[0]);
    NegateVector(&emitter1.up, (const VEC3 *)&self->matrix.row[1]);
    CopyVector(&emitter1.pos, pos);
    CopyVector(&emitter1.velocity, &G_ZeroVector);
    emitter1.cosAngle = 0.9659258f;
    emitter1.unk_34 = 0.0f;
    emitter1.unk_38 = 0.0f;
    emitter1.config = &state->config1;
    emitter1.unk_4C = 0.0f;
    EmitCone(D_L22_0027C3EC, &emitter1, &state->time1, 40.0f * (1.0f / 50.0f));
}
