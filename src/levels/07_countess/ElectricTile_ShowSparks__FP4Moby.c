/* ElectricTile_ShowSparks__FP4Moby -- 2692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits dust at the four points of the tile's electric arc. At a fixed
 * interval the points are moved at random within the tile and the three
 * electric lines between them are drawn. Both emission counters start at one on
 * every pass, so the start time computed for the dust is always zero and the
 * fraction the emitters hand back is never read.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 up;                        /* 0x10 */
    float pad_1C;
    VEC3 forward;                   /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct TileState {
    VEC3 points[4];                 /* 0x00 */
    int timer;                      /* 0x30 */
    unsigned char alongForward;     /* 0x34 */
} TileState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    TileState *state;               /* 0x58 */
} Moby;

typedef struct DUST_Config DUST_Config;
typedef struct ElectricLineConfig { int unk_00; } ElectricLineConfig;

typedef struct DUST_ConeEmitter {
    MATRIX3 basis;                  /* 0x00 */
    VEC3 center;                    /* 0x24 */
    float minCosine;                /* 0x30 */
    float radius0;                  /* 0x34 */
    float radius1;                  /* 0x38 */
    const DUST_Config *config;      /* 0x3C */
    VEC3 velocity;                  /* 0x40 */
    void *parent;                   /* 0x4C */
} DUST_ConeEmitter;

typedef struct DUST_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0, radius1;         /* 0x0C */
    float height0, height1;         /* 0x14 */
    const DUST_Config *config;      /* 0x1C */
} DUST_SphereEmitter;

typedef struct ElectricLineEmitParams {
    VEC3 end;                       /* 0x00 */
    VEC3 start;                     /* 0x0C */
    float scale;                    /* 0x18 */
} ElectricLineEmitParams;

typedef struct { unsigned int value; } SparkInterval;

extern SparkInterval D_L07_0025B1EC;
extern int D_L07_0025B1F0;
extern int D_L07_0025B1F4;
typedef struct { float value; } SparkJitter;

extern SparkJitter D_L07_0025B1E8;
extern int D_L07_0025B1B8;
extern const ElectricLineConfig D_L07_0025B1C0;
extern const DUST_Config D_L07_00299248;
extern const DUST_Config D_L07_00299280;

extern int rand(void);
extern float floorf(float x);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *dst, const MATRIX4 *src);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int wanted, float age, float step);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int wanted, float age, float step);
extern void ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(int system, ElectricLineEmitParams *params, const ElectricLineConfig *config, Moby *moby);

static __inline__ int RandomInt(int range)
{
    return range ? rand() % range : 0;
}

static __inline__ int RandomIntRange(int low, int high)
{
    return low + RandomInt(high - low);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void MoveAlong(float *v, const float *direction, float distance)
{
    v[0] += direction[0] * distance;
    v[1] += direction[1] * distance;
    v[2] += direction[2] * distance;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ const float *Clamp(const float *v, const float *low, const float *high)
{
    return *v < *low ? low : Min(v, high);
}

#define LIMIT(value, center) \
    { \
        float low = (center) + -0.3f; \
        float high = (center) + 0.3f; \
        (value) = *Clamp(&(value), &low, &high); \
    }

static __inline__ void EmitCone(int system, const DUST_ConeEmitter *emitter, float *time, float rate)
{
    float minimum = 0.0f;
    float old = *time;
    float now = old + rate;
    float step = 1.0f / rate;
    float whole = floorf(now);

    if (whole > minimum) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)whole, (1.0f - old) * step, step);
        *time = now - whole;
    } else {
        *time = now;
    }
}

static __inline__ void EmitSphere(int system, const DUST_SphereEmitter *emitter, float *time, float rate)
{
    float minimum = 0.0f;
    float old = *time;
    float now = old + rate;
    float step = 1.0f / rate;
    float whole = floorf(now);

    if (whole > minimum) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)whole, (1.0f - old) * step, step);
        *time = now - whole;
    } else {
        *time = now;
    }
}

void ElectricTile_ShowSparks__FP4Moby(Moby *self)
{
    TileState *state = self->state;
    unsigned int i;

    state->timer++;
    if (state->timer > D_L07_0025B1EC.value * 3) {
        if (state->timer > RandomIntRange(D_L07_0025B1EC.value * 3, D_L07_0025B1F0)) {
            state->timer = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        {
            DUST_ConeEmitter cone;
            float time = 1.0f;

            cone.minCosine = 0.99f;
            Copy(&cone.center, &state->points[i]);
            VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&cone.basis, &self->matrix);
            cone.radius0 = 0.0f;
            cone.radius1 = 0.0f;
            cone.config = &D_L07_00299248;
            cone.parent = 0;
            Set(&cone.velocity, 0.0f, 0.0f, 0.0f);
            EmitCone(D_L07_0025B1F4, &cone, &time, 0.0025f);
        }
        {
            DUST_SphereEmitter sphere;
            float time = 1.0f;

            Copy(&sphere.center, &state->points[i]);
            sphere.radius0 = 0.0f;
            sphere.radius1 = 0.01f;
            sphere.height0 = -1.0f;
            sphere.height1 = 1.0f;
            sphere.config = &D_L07_00299280;
            EmitSphere(D_L07_0025B1F4, &sphere, &time, 0.01f);
        }
    }
    if (state->timer % D_L07_0025B1EC.value == 0) {
        ElectricLineEmitParams line;

        if (state->alongForward) {
            MoveAlong(&state->points[0].x, &self->matrix.forward.x, RandomRange(-D_L07_0025B1E8.value, D_L07_0025B1E8.value));
            LIMIT(state->points[0].x, self->matrix.pos.x);
            LIMIT(state->points[0].z, self->matrix.pos.z);
            MoveAlong(&state->points[3].x, &self->matrix.forward.x, RandomRange(-D_L07_0025B1E8.value, D_L07_0025B1E8.value));
            LIMIT(state->points[3].x, self->matrix.pos.x);
            LIMIT(state->points[3].z, self->matrix.pos.z);
        } else {
            MoveAlong(&state->points[0].x, &self->matrix.right.x, RandomRange(-D_L07_0025B1E8.value, D_L07_0025B1E8.value));
            LIMIT(state->points[0].x, self->matrix.pos.x);
            LIMIT(state->points[0].z, self->matrix.pos.z);
            MoveAlong(&state->points[3].x, &self->matrix.right.x, RandomRange(-D_L07_0025B1E8.value, D_L07_0025B1E8.value));
            LIMIT(state->points[3].x, self->matrix.pos.x);
            LIMIT(state->points[3].z, self->matrix.pos.z);
        }
        for (i = 1; i < 3; i++) {
            MoveAlong(&state->points[i].x, &self->matrix.right.x, RandomRange(-D_L07_0025B1E8.value, D_L07_0025B1E8.value));
            MoveAlong(&state->points[i].x, &self->matrix.forward.x, RandomRange(-D_L07_0025B1E8.value, D_L07_0025B1E8.value));
            LIMIT(state->points[i].x, self->matrix.pos.x);
            LIMIT(state->points[i].z, self->matrix.pos.z);
            state->points[i].y = self->matrix.pos.y;
        }
        Copy(&line.end, &state->points[0]);
        Copy(&line.start, &state->points[1]);
        line.scale = RandomRange(0.0f, 1.25f);
        ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(D_L07_0025B1B8, &line, &D_L07_0025B1C0, 0);
        for (i = 1; i < 3; i++) {
            Copy(&line.end, &state->points[i]);
            Copy(&line.start, &state->points[i + 1]);
            line.scale = RandomRange(0.0f, 1.25f);
            ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(D_L07_0025B1B8, &line, &D_L07_0025B1C0, 0);
        }
    }
}
