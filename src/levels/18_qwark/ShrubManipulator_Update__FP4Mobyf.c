/* ShrubManipulator_Update__FP4Mobyf -- 2124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the shrubs of a manipulator: each part turns, goes to and fro around its place, and swells and
 * shrinks; the model of the linked shrub is then placed by the new matrix. As in the retail code, the
 * fourth components of the matrix rows and of the scale copied to the model are never set.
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

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef struct AMtxQ { u128 r[4]; } AMtxQ;
typedef struct VEC4 { float x, y, z, w; } VEC4;

/* The one-byte bool of C++, which comes back in a register of its own size. */
typedef struct Bool { unsigned char value; } Bool;

typedef struct RGBA8 { unsigned char r, g, b, a; } RGBA8;

/* A node of the scene graph. */
typedef struct ApeObj {
    char pad00[0x10];
    AMtx ltm;                         /* 0x10 */
    char pad50[0x40];
    AVec3 scale;                      /* 0x90 */
    unsigned long long flagsLow : 34; /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long flagsMid : 6;
    unsigned long long opacity : 8;
    unsigned long long flagsHigh : 15;
    char padA8[0x24];
    struct ApeClass *cls;             /* 0xCC */
    char padD0[0x48];
    int texture;                      /* 0x118 */
    char pad11C[0x14];
    RGBA8 tint;                       /* 0x130 */
} ApeObj;

typedef struct ApeClass { char pad00[0x60]; unsigned id; } ApeClass;
extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *self);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

static __inline__ Bool IsNear(float a, float b, float epsilon)
{
    Bool near;

    near.value = EeAbs(a - b) < epsilon;
    return near;
}

static __inline__ Bool SameVec(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool same;

    same.value = 0;
    if (IsNear(a->x, b->x, epsilon).value && IsNear(a->y, b->y, epsilon).value && IsNear(a->z, b->z, epsilon).value)
        same.value = 1;
    return same;
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->r[i];
}

static __inline__ void CopyMtx4(AMtx *dst, const AMtx *src)
{
    u128 a = ((const AMtxQ *)src)->r[0];
    u128 b = ((const AMtxQ *)src)->r[1];
    u128 c = ((const AMtxQ *)src)->r[2];
    u128 d = ((const AMtxQ *)src)->r[3];

    ((AMtxQ *)dst)->r[0] = a;
    ((AMtxQ *)dst)->r[1] = b;
    ((AMtxQ *)dst)->r[2] = c;
    ((AMtxQ *)dst)->r[3] = d;
}

static __inline__ void SetScale(ApeObj *obj, const AVec3 *s)
{
    *(u128 *)&obj->scale = *(const u128 *)s;
    obj->scaled = !SameVec(&obj->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(obj);
}

static __inline__ void SetLtm(ApeObj *obj, const AMtx *m)
{
    CopyMtx4(&obj->ltm, m);
    Dirty__6ApeObj(obj);
}

static __inline__ void SetXyz(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void PutPos(AVec3 *d, const VEC4 *s)
{
    SetXyz(d, s->x, s->y, s->z);
}

/* A matrix of the engine from the first three numbers of four full rows. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Places a scene node by a matrix of full rows: the scale is taken out of the matrix and goes to the node's
   own scale. One class of nodes gets its scale back to one when the matrix has none. */
static __inline__ void PlaceKindOnRows(ApeObj *obj, const VEC4 *row)
{
    AVec3 scale;
    AMtx m;
    AMtx t;
    int scaled;

    MtxFromRows(&t, row);
    CopyMtx4(&m, &t);
    scaled = 0;
    scale.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.x = EeSqrt(scale.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.y = EeSqrt(scale.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.z = EeSqrt(scale.z);
        Normalize(Row(&m, 2));
    }
    if (scaled)
        SetScale(obj, &scale);
    else if (obj->cls->id == 0x6B11F90E)
        SetScale(obj, &_10AVec3Const$ONE);
    SetLtm(obj, &m);
}

static __inline__ void PlaceObjKindOnRows(ApeObj *obj, const VEC4 *row)
{
    if (obj)
        PlaceKindOnRows(obj, row);
}

typedef struct Moby Moby;
typedef struct MobyClass MobyClass;

/* A game object; its first four rows are its matrix. */
struct Moby {
    VEC4 mtx[4];                    /* 0x00 */
    MobyClass *cls;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad47;
    void *owner;                    /* 0x48 */
    ApeObj *obj;                    /* 0x4C */
    struct MobyType *type;          /* 0x50 */
    void *params;                   /* 0x54 */
    void *content;                  /* 0x58 */
    unsigned uid;                   /* 0x5C */
    char pad60[4];
    int flags;                      /* 0x64 */
    unsigned color;                 /* 0x68 */
    unsigned tint;                  /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short texture;         /* 0x74 */
    char pad76;
    unsigned char updateDist;       /* 0x77 */
    char pad78[3];
    unsigned char group;            /* 0x7B */
};

typedef struct Matrix { float m[4][4]; } Matrix;

typedef struct Shrub {
    VEC4 mtx[4];                    /* 0x00 */
    int unk_40;                     /* 0x40 */
    ApeObj *obj;                    /* 0x44 */
} Shrub;

typedef struct ShrubLink { Shrub *shrub; } ShrubLink;

typedef struct Manipulator {
    ShrubLink links[8];             /* 0x00 */
    float degrees[3];               /* 0x20 */
    float angles[3];                /* 0x2C */
    float amplitudes[3];            /* 0x38 */
    float phases[3];                /* 0x44 */
    float wave_time;                /* 0x50 */
    float phase_step;               /* 0x54 */
    float shape;                    /* 0x58 */
    float waveform;                 /* 0x5C */
    float scale_time;               /* 0x60 */
    float scale_step;               /* 0x64 */
    float scale_limit;              /* 0x68 */
    float scale_clock;              /* 0x6C */
    float percents[3][8];           /* 0x70 */
    float phase_offsets[3][8];      /* 0xD0 */
    float origins[3][8];            /* 0x130 */
    Matrix *parts[8];               /* 0x190 */
    Matrix scale_matrix;            /* 0x1B0 */
    float setting_1F0;              /* 0x1F0 */
    float setting_1F4;              /* 0x1F4 */
    float alternate_scale;          /* 0x1F8 */
    unsigned int part_count;        /* 0x1FC */
} Manipulator;

extern void VEC_ConstructRotXMat4__FP7MATRIX4f(Matrix *out, float angle);
extern void VEC_ConstructRotYMat4__FP7MATRIX4f(Matrix *out, float angle);
extern void VEC_ConstructRotZMat4__FP7MATRIX4f(Matrix *out, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(Matrix *out, const Matrix *a, const Matrix *b);
extern float ShrubManipulator_Move__Ffff(float amplitude, float phase, float waveform);

static __inline__ float WrapPhase(float phase)
{
    if (phase > 1.0f)
        return phase - 1.0f;
    if (phase < -1.0f)
        return phase + 1.0f;
    return phase;
}

static __inline__ void SetMatrixScale(Manipulator *data, float scale)
{
    data->scale_matrix.m[0][0] = scale;
    data->scale_matrix.m[1][1] = scale;
    data->scale_matrix.m[2][2] = scale;
}

void ShrubManipulator_Update__FP4Mobyf(Moby *self, float dt)
{
    Manipulator *data = self->params;
    unsigned int i;

    for (i = 0; i < data->part_count; i++) {
        Matrix turn;
        float phase;
        float displacement;

        if (data->degrees[0] != 0.0f) {
            VEC_ConstructRotXMat4__FP7MATRIX4f(&turn, data->angles[0]);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(data->parts[i], &turn, data->parts[i]);
        }
        if (data->degrees[1] != 0.0f) {
            VEC_ConstructRotYMat4__FP7MATRIX4f(&turn, data->angles[1]);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(data->parts[i], &turn, data->parts[i]);
        }
        if (data->degrees[2] != 0.0f) {
            VEC_ConstructRotZMat4__FP7MATRIX4f(&turn, data->angles[2]);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(data->parts[i], &turn, data->parts[i]);
        }
        phase = WrapPhase(data->phases[0] + data->phase_offsets[0][i]);
        displacement = ShrubManipulator_Move__Ffff(data->amplitudes[0], phase, data->waveform);
        data->parts[i]->m[3][0] = data->origins[0][i] + displacement;

        phase = WrapPhase(data->phases[1] + data->phase_offsets[1][i]);
        displacement = ShrubManipulator_Move__Ffff(data->amplitudes[1], phase, data->waveform);
        data->parts[i]->m[3][1] = data->origins[1][i] + displacement;

        phase = WrapPhase(data->phases[2] + data->phase_offsets[2][i]);
        displacement = ShrubManipulator_Move__Ffff(data->amplitudes[2], phase, data->waveform);
        data->parts[i]->m[3][2] = data->origins[2][i] + displacement;

        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(data->parts[i], data->parts[i], &data->scale_matrix);
        if (data->links[i].shrub != 0)
            PlaceObjKindOnRows(data->links[i].shrub->obj, data->links[i].shrub->mtx);
    }
    data->phases[0] = WrapPhase(data->phases[0] + data->phase_step);
    data->phases[1] = WrapPhase(data->phases[1] + data->phase_step);
    data->phases[2] = WrapPhase(data->phases[2] + data->phase_step);
    data->scale_clock += data->scale_step;
    if (data->scale_clock >= data->scale_limit - 1.0f) {
        if (data->scale_matrix.m[0][0] == data->scale_step + 1.0f)
            SetMatrixScale(data, data->alternate_scale);
        else
            SetMatrixScale(data, data->scale_step + 1.0f);
        data->scale_clock = 0.0f;
    }
}
