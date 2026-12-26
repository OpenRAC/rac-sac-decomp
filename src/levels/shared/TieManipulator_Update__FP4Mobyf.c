/* TieManipulator_Update__FP4Mobyf -- 2360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves up to eight pieces of level geometry: turns each one about the enabled axes, puts it
 * at its origin plus a wave offset per axis, scales it and places its render object, then
 * advances the wave phases and the clock that switches between two scales.
 * The retail code also works out the wave phases of the first two axes and then uses the
 * third one for all three. The fourth components of the local matrix rows, and of the scale
 * measured from them, are never set, but they are copied with the others.
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/05_medical_outpost/LEVEL_05_1B4338.c.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

/* A vector of the engine: four floats in one quadword. */
typedef union AVec3 {
    u128 q;
    struct { float x, y, z; } v;
} AVec3;

typedef struct AMtx { AVec3 row[4]; } AMtx;

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                  /* 0x60 */
} ApeGeomDef;

typedef struct ObjectColor {
    unsigned char c[4];
} ObjectColor;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                           /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                        /* 0x90 */
    unsigned long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long scaled : 1;
    unsigned long unk_A0_35 : 6;
    unsigned long opacity : 8;
    unsigned long unk_A0_49 : 15;
    char pad_A8[0x24];
    ApeGeomDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    unsigned int hiddenParts;           /* 0x118 */
    char pad_11C[0x14];
    ObjectColor color;                  /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ AVec3 *Row(AMtx *m, int index)
{
    return &m->row[index];
}

static __inline__ void SetVec(AVec3 *a, const VEC4 *b)
{
    float x = b->x;
    float y = b->y;
    float z = b->z;

    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* The bool a comparison gives: a single byte. */
typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

static __inline__ Bool IsNear(float a, float b, float epsilon)
{
    Bool near;

    near.value = EeAbs(a - b) < epsilon;
    return near;
}

static __inline__ Bool IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = IsNear(a->v.x, b->v.x, epsilon).value && IsNear(a->v.y, b->v.y, epsilon).value
        && IsNear(a->v.z, b->v.z, epsilon).value;
    return equal;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void SetMatrix(ApeObj *object, const AMtx *m)
{
    CopyMtx(&object->mtx, m);
    Dirty__6ApeObj(object);
}

static __inline__ void ToAMtx(AMtx *out, const MATRIX4 *m)
{
    AMtx t;

    SetVec(Row(&t, 0), &m->row[0]);
    SetVec(Row(&t, 1), &m->row[1]);
    SetVec(Row(&t, 2), &m->row[2]);
    SetVec(Row(&t, 3), &m->row[3]);
    CopyMtx(out, &t);
}

/* Places a render object by a matrix whose axes may carry a scale. */
static __inline__ void SetObjectMatrix(ApeObj *object, const MATRIX4 *matrix)
{
    AVec3 scale;
    AMtx m;
    int scaled;

    if (object == 0)
        return;
    ToAMtx(&m, matrix);
    scaled = 0;
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled) {
        SetScale(object, &scale);
    } else if (object->def->hash == 0x6B11F90E) {
        SetScale(object, &_10AVec3Const$ONE);
    }
    SetMatrix(object, &m);
}

typedef struct Tie {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[8];
    ApeObj *object;                     /* 0x48 */
} Tie;

typedef struct TieLink {
    Tie *tie;                           /* 0x00 */
} TieLink;

typedef struct TieManipulatorParams {
    TieLink links[8];                   /* 0x000 */
    float degrees[3];                   /* 0x020 */
    float angles[3];                    /* 0x02C */
    float amplitudes[3];                /* 0x038 */
    float phases[3];                    /* 0x044 */
    float waveTime;                     /* 0x050 */
    float phaseStep;                    /* 0x054 */
    float shape;                        /* 0x058 */
    float waveform;                     /* 0x05C */
    float scaleTime;                    /* 0x060 */
    float scaleStep;                    /* 0x064 */
    float scaleLimit;                   /* 0x068 */
    float scaleClock;                   /* 0x06C */
    float percents[3][8];               /* 0x070 */
    float phaseOffsets[3][8];           /* 0x0D0 */
    float origins[3][8];                /* 0x130 */
    Tie *ties[8];                       /* 0x190 */
    MATRIX4 scaleMatrix;                /* 0x1B0 */
    float updateDistance;               /* 0x1F0 */
    float drawDistance;                 /* 0x1F4 */
    float inverseScale;                 /* 0x1F8 */
    unsigned short tieCount;            /* 0x1FC */
    unsigned char localSpace;           /* 0x1FE */
} TieManipulatorParams;

typedef struct Moby {
    char pad_00[0x54];
    TieManipulatorParams *params;       /* 0x54 */
} Moby;

extern void VEC_ConstructRotXMat4__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void VEC_ConstructRotZMat4__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern float TieManipulator_Move__Ffff(float amplitude, float phase, float waveform);

static __inline__ float WrapPhase(float phase)
{
    if (phase > 1.0f)
        return phase - 1.0f;
    if (phase < -1.0f)
        return phase + 1.0f;
    return phase;
}

static __inline__ void SetUniformScale(TieManipulatorParams *params, float scale)
{
    params->scaleMatrix.row[0].x = scale;
    params->scaleMatrix.row[1].y = scale;
    params->scaleMatrix.row[2].z = scale;
}

static __inline__ void SetXYZ(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void AddScaledTo(VEC3 *v, const VEC3 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

/* Applies a rotation in front of a matrix. */
static __inline__ void RotateMatrix(MATRIX4 *m, const MATRIX4 *rotation)
{
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(m, rotation, m);
}

static __inline__ void PlaceTie(Tie *tie)
{
    if (tie != 0)
        SetObjectMatrix(tie->object, &tie->matrix);
}

void TieManipulator_Update__FP4Mobyf(Moby *moby, float dt)
{
    TieManipulatorParams *params = moby->params;
    unsigned int i;

    for (i = 0; i < params->tieCount; i++) {
        MATRIX4 rotation;
        float phase;

        if (params->degrees[0] != 0.0f) {
            VEC_ConstructRotXMat4__FP7MATRIX4f(&rotation, params->angles[0]);
            RotateMatrix(&params->ties[i]->matrix, &rotation);
        }
        if (params->degrees[1] != 0.0f) {
            VEC_ConstructRotYMat4__FP7MATRIX4f(&rotation, params->angles[1]);
            RotateMatrix(&params->ties[i]->matrix, &rotation);
        }
        if (params->degrees[2] != 0.0f) {
            VEC_ConstructRotZMat4__FP7MATRIX4f(&rotation, params->angles[2]);
            RotateMatrix(&params->ties[i]->matrix, &rotation);
        }
        phase = WrapPhase(params->phases[0] + params->phaseOffsets[0][i]);
        phase = WrapPhase(params->phases[1] + params->phaseOffsets[1][i]);
        phase = WrapPhase(params->phases[2] + params->phaseOffsets[2][i]);
        if (params->localSpace) {
            VEC3 origin;
            Tie *tie;

            SetXYZ(&origin, params->origins[0][i], params->origins[1][i], params->origins[2][i]);
            tie = params->ties[i];
            AddScaled((VEC3 *)&tie->matrix.row[3], &origin, (VEC3 *)&tie->matrix.row[0], TieManipulator_Move__Ffff(params->amplitudes[0], phase, params->waveform));
            AddScaledTo((VEC3 *)&tie->matrix.row[3], (VEC3 *)&tie->matrix.row[1], TieManipulator_Move__Ffff(params->amplitudes[1], phase, params->waveform));
            AddScaledTo((VEC3 *)&tie->matrix.row[3], (VEC3 *)&tie->matrix.row[2], TieManipulator_Move__Ffff(params->amplitudes[2], phase, params->waveform));
        } else {
            params->ties[i]->matrix.row[3].x = params->origins[0][i] + TieManipulator_Move__Ffff(params->amplitudes[0], phase, params->waveform);
            params->ties[i]->matrix.row[3].y = params->origins[1][i] + TieManipulator_Move__Ffff(params->amplitudes[1], phase, params->waveform);
            params->ties[i]->matrix.row[3].z = params->origins[2][i] + TieManipulator_Move__Ffff(params->amplitudes[2], phase, params->waveform);
        }
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&params->ties[i]->matrix, &params->ties[i]->matrix, &params->scaleMatrix);
        PlaceTie(params->links[i].tie);
    }
    params->phases[0] = WrapPhase(params->phases[0] + params->phaseStep);
    params->phases[1] = WrapPhase(params->phases[1] + params->phaseStep);
    params->phases[2] = WrapPhase(params->phases[2] + params->phaseStep);
    params->scaleClock += params->scaleStep;
    if (params->scaleLimit - 1.0f <= params->scaleClock) {
        float scale = params->scaleStep + 1.0f;

        if (params->scaleMatrix.row[0].x == scale)
            SetUniformScale(params, params->inverseScale);
        else
            SetUniformScale(params, scale);
        params->scaleClock = 0.0f;
    }
}
