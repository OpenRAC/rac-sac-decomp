/* TieRotator_Update__FP4Mobyf -- 1624 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns a tie back and forth between two angles: eases it to the angle it goes
 * to, waits there, then picks the next angle, at random or the one it came from.
 * The fourth components of the local matrix rows, and of the scale measured from
 * them, are never set; they are copied to the object with the others.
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
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 6;
    unsigned long long opacity : 8;
    unsigned long long unk_A0_49 : 15;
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

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(EeAbs(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ int IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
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

typedef struct TieRotatorParams {
    float minAngle;                     /* 0x00 */
    float range;                        /* 0x04 */
    float speed;                        /* 0x08 */
    TieLink link;                       /* 0x0C */
    unsigned char random;               /* 0x10 */
    float slope;                        /* 0x14 */
    float wait;                         /* 0x18 */
} TieRotatorParams;

typedef struct TieRotatorState {
    float angle;                        /* 0x00 */
    float timer;                        /* 0x04 */
    float from;                         /* 0x08 */
    float to;                           /* 0x0C */
    float rate;                         /* 0x10 */
    float t;                            /* 0x14 */
} TieRotatorState;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;                       /* 0x10 */
    char pad_1C[0x29];
    unsigned char state;                /* 0x45 */
    char pad_46[0xE];
    TieRotatorParams *params;           /* 0x54 */
    TieRotatorState *vars;              /* 0x58 */
} Moby;

extern int rand(void);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(MATRIX4 *out, float x, float y, float z, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * (1.0f / 2147483648.0f));
}

/* Cubic through y1 at 0 and y2 at 1, shaped by the values before and after. */
static __inline__ float CubicInterpolate(float y0, float y1, float y2, float y3, float t)
{
    float t2 = t * t;
    float a0 = y3 - y2 - y0 + y1;
    float a1 = y0 - y1 - a0;
    float a2 = y2 - y0;

    return a0 * t2 * t + a1 * t2 + a2 * t + y1;
}

static __inline__ float EaseCurve(float from, float to, float tension, float t)
{
    return CubicInterpolate(to - tension, from, to, tension + from, t);
}

void TieRotator_Update__FP4Mobyf(Moby *self, float dt)
{
    TieRotatorParams *params = self->params;
    TieRotatorState *vars = self->vars;

    MATRIX4 rotation;
    float angle;

    switch (self->state) {
    case 0:
        vars->t += vars->rate;
        angle = vars->from + (vars->to - vars->from) * EaseCurve(0.0f, 1.0f, params->slope, vars->t);
        VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&rotation, self->forward.x, self->forward.y, self->forward.z,
            (angle - vars->angle) * 3.14159274f / 180.0f);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&params->link.tie->matrix, &rotation, &params->link.tie->matrix);
        vars->angle = angle;
        if (vars->t >= 1.0f) {
            vars->timer = params->wait;
            self->state = 1;
        }
        break;
    case 1:
        vars->timer -= 1.0f / 25.0f;
        if (vars->timer <= 0.0f) {
            if (params->random) {
                float distance;

                vars->from = vars->to;
                vars->to = RandomFloat(0.0f, params->minAngle + params->range);
                distance = __builtin_fabsf(vars->to - vars->from);
                vars->rate = 1.0f / (distance / params->speed * 25.0f);
            } else {
                float from = vars->from;

                vars->from = vars->to;
                vars->to = from;
            }
            vars->t = 0.0f;
            self->state = 0;
        }
        break;
    }
    SetObjectMatrix(params->link.tie->object, &params->link.tie->matrix);
}
