/* GCLASER_DoCoolEffect__FP4Moby -- 1336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the two dust emitters of Giant Clank's laser at each muzzle in turn,
 * facing backwards, and emits the particles that are due while it cools down.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct LaserState {
    float smokeTime[2];             /* 0x00 */
    float flareTime[2];             /* 0x08 */
    char pad_10[0x1C];
    unsigned char flaring;          /* 0x2C */
} LaserState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    LaserState *state;              /* 0x58 */
} Moby;

typedef struct DUST_Config {
    float unk_00[14];               /* 0x00 */
} DUST_Config;

typedef struct DUST_ConeEmitter {
    MATRIX43 matrix;                /* 0x00 */
    char pad_30[0xC];
    const DUST_Config *config;      /* 0x3C */
    char pad_40[0xC];
    Moby *parent;                   /* 0x4C */
} DUST_ConeEmitter;

/* The registered particle system: its index in the system table. */
typedef struct ParticleSystemRef {
    int index;                      /* 0x00 */
} ParticleSystemRef;

extern VEC3 D_L24_002213D0;
extern VEC3 D_L24_002213DC;
extern ParticleSystemRef D_L24_00221400;
extern DUST_ConeEmitter D_L24_00221408;
extern float D_L24_00221458;
extern ParticleSystemRef D_L24_0022145C;
extern DUST_ConeEmitter D_L24_00221460;
extern float D_L24_002214B0;
extern const DUST_Config D_L24_0025A658;
extern const DUST_Config D_L24_0025A690;

extern float floorf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count,
    float start, float step);

static __inline__ void VEC_Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Negate(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

/* Emits as many particles as fit in the time gathered so far, and keeps the rest. */
static __inline__ void EmitOverTime(int system, float *time, const DUST_ConeEmitter *emitter, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

void GCLASER_DoCoolEffect__FP4Moby(Moby *self)
{
    LaserState *state = self->state;
    DUST_Config smoke;
    DUST_Config flare;

    VEC_Negate(&D_L24_00221408.matrix.row[2], &self->matrix.row[2]);
    VEC_Copy(&D_L24_00221408.matrix.row[1], &self->matrix.row[1]);
    VEC_Copy(&D_L24_00221408.matrix.row[0], &self->matrix.row[0]);
    VEC_Negate(&D_L24_00221460.matrix.row[2], &self->matrix.row[2]);
    VEC_Copy(&D_L24_00221460.matrix.row[1], &self->matrix.row[1]);
    VEC_Copy(&D_L24_00221460.matrix.row[0], &self->matrix.row[0]);
    smoke = D_L24_0025A658;
    D_L24_00221408.config = &smoke;
    flare = D_L24_0025A690;
    D_L24_00221460.config = &flare;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&D_L24_00221408.matrix.pos, &self->matrix, &D_L24_002213D0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&D_L24_00221460.matrix.pos, &self->matrix, &D_L24_002213D0);
    if (state->flaring) {
        EmitOverTime(D_L24_0022145C.index, &state->flareTime[0], &D_L24_00221460, D_L24_002214B0);
    }
    EmitOverTime(D_L24_00221400.index, &state->smokeTime[0], &D_L24_00221408, D_L24_00221458);

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&D_L24_00221408.matrix.pos, &self->matrix, &D_L24_002213DC);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&D_L24_00221460.matrix.pos, &self->matrix, &D_L24_002213DC);
    if (state->flaring) {
        EmitOverTime(D_L24_0022145C.index, &state->flareTime[1], &D_L24_00221460, D_L24_002214B0);
    }
    EmitOverTime(D_L24_00221400.index, &state->smokeTime[1], &D_L24_00221408, D_L24_00221458);
}
