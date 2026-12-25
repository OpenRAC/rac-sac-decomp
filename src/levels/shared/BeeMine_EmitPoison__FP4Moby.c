/* BeeMine_EmitPoison__FP4Moby -- 1040 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a poisonous hive give off its two kinds of smoke, at half the rate from
 * mode 4 on; from then on two rings of smoke at ground height are emitted as
 * well. The rings keep no fraction of a particle for the next update: what the
 * shared emission helper leaves over for them is dropped.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct BeeMineState {
    char pad_000[0x2EC];
    float groundHeight;     /* 0x2EC */
    float emission2;        /* 0x2F0 */
    float emission1;        /* 0x2F4 */
} BeeMineState;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x05];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    BeeMineState *state;    /* 0x58 */
} Moby;

typedef struct PAR_SystemIdOrGroup {
    int system;             /* 0x00 */
    int group;              /* 0x04 */
} PAR_SystemIdOrGroup;

struct SmokeConfig;

typedef struct SmokeConeEmitter {
    const MATRIX4 *matrix;              /* 0x00 */
    float angle;                        /* 0x04 */
    const struct SmokeConfig *config;   /* 0x08 */
} SmokeConeEmitter;

typedef struct SmokeCircleEmitter {
    const MATRIX4 *matrix;              /* 0x00 */
    float angle;                        /* 0x04 */
    float radius;                       /* 0x08 */
    const struct SmokeConfig *config;   /* 0x0C */
} SmokeCircleEmitter;

#define BEEMINE_RELEASING 4
#define DEGREES(x) ((x) * 3.14159274f / 180.0f)

extern int D_L03_00295258;
extern int D_L03_0029525C;
extern const struct SmokeConfig D_L03_002D6458;
extern const struct SmokeConfig D_L03_002D6498;
extern const struct SmokeConfig D_L03_002D64D8;
extern const struct SmokeConfig D_L03_002D6518;

extern float floorf(float x);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(
    PAR_SystemIdOrGroup *target, const SmokeConeEmitter *emitter, int count, float start, float step);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff(
    PAR_SystemIdOrGroup *target, const SmokeCircleEmitter *emitter, int count, float start, float step);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

/* Emits a number of particles per update and keeps the fraction left over for the next one. */
static __inline__ void EmitContinuous(int system, const SmokeConeEmitter *emitter, float *emission,
                                      float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *emission;
    float total = before + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        PAR_SystemIdOrGroup target;

        target.system = system;
        target.group = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(
            &target, emitter, (int)count, (1.0f - before) * step, step);
        *emission = total - count;
    } else {
        *emission = total;
    }
}

/* The same for a ring of smoke. */
static __inline__ void EmitRingContinuous(int system, const SmokeCircleEmitter *emitter, float *emission,
                                          float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *emission;
    float total = before + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        PAR_SystemIdOrGroup target;

        target.system = system;
        target.group = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff(
            &target, emitter, (int)count, (1.0f - before) * step, step);
        *emission = total - count;
    } else {
        *emission = total;
    }
}

/* Emits the rings of this update alone; the fraction left over is dropped. */
static __inline__ void EmitRing(int system, const SmokeCircleEmitter *emitter, float rate)
{
    float emission = 0.0f;

    EmitRingContinuous(system, emitter, &emission, rate);
}

void BeeMine_EmitPoison__FP4Moby(Moby *self)
{
    BeeMineState *state = self->state;

    {
        MATRIX4 matrix;
        SmokeConeEmitter emitter;
        float rate;

        CopyMatrix(&matrix, &self->matrix);
        matrix.row[3].y += 0.35f;
        emitter.angle = DEGREES(80.0f);
        emitter.config = &D_L03_002D6458;
        emitter.matrix = &matrix;
        rate = 1.0f;
        if (self->mode >= BEEMINE_RELEASING) {
            rate = 0.5f;
        }
        EmitContinuous(D_L03_00295258, &emitter, &state->emission1, rate);
        emitter.angle = DEGREES(45.0f);
        emitter.config = &D_L03_002D6498;
        EmitContinuous(D_L03_0029525C, &emitter, &state->emission2, rate);
    }

    if (self->mode >= BEEMINE_RELEASING) {
        SmokeCircleEmitter emitter;
        MATRIX4 matrix;

        CopyMatrix(&matrix, &self->matrix);
        matrix.row[3].y = state->groundHeight;
        emitter.angle = DEGREES(80.0f);
        emitter.radius = 0.8f;
        emitter.config = &D_L03_002D64D8;
        emitter.matrix = &matrix;
        EmitRing(D_L03_00295258, &emitter, 1.0f);
        emitter.config = &D_L03_002D6518;
        EmitRing(D_L03_0029525C, &emitter, 1.0f);
    }
}
