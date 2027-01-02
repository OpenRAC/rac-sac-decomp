/* Lvl04PistonBoss_Spawn__FP7MATRIX4ffffffffP5CurveffUcfP4MobyP7Triggerb -- 2792 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the piston boss into the level: its lower half at the start of its curve, or
 * where it was asked for, and the grunt that is its upper half turned the other way.
 * Its timings become per-frame rates, and the end points of both halves are worked out.
 * The position of the upper half is first set to the high start point that the creation of the boss left, and is
 * overwritten before it is read, as in the retail code. The fourth components of the measured scale and of the
 * matrix rows copied to the render object are never set.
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

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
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

struct Moby;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                       /* 0x04 */
    char pad_08[0xC];
    unsigned char numPoints;            /* 0x14 */
} Curve;

typedef struct PistonBossParams {
    float halfGap;                      /* 0x00 */
    float field_04;                     /* 0x04 */
    float field_08;                     /* 0x08 */
    float field_0C;                     /* 0x0C */
    float field_10;                     /* 0x10 */
    float field_14;                     /* 0x14 */
    float field_18;                     /* 0x18 */
    float field_1C;                     /* 0x1C */
    struct Moby *other;                 /* 0x20 */
    Curve *curve;                       /* 0x24 */
    float field_28;                     /* 0x28 */
    char pad_2C[4];
    unsigned char field_30;             /* 0x30 */
    unsigned char field_31;             /* 0x31 */
    float field_34;                     /* 0x34 */
    struct Moby *field_38;              /* 0x38 */
    char pad_3C[0xC];
    void *trigger;                      /* 0x48 */
} PistonBossParams;

typedef struct PistonBossState {
    char pad_00[0x18];
    MATRIX4 start;                      /* 0x18 */
    MATRIX4 otherStart;                 /* 0x58 */
    VEC3 center;                        /* 0x98 */
    VEC3 lowStart;                      /* 0xA4 */
    VEC3 highStart;                     /* 0xB0 */
    VEC3 lowEnd;                        /* 0xBC */
    VEC3 highEnd;                       /* 0xC8 */
    char pad_D4[0xC];
    float field_E0;                     /* 0xE0 */
    char pad_E4[9];
    unsigned char field_ED;             /* 0xED */
} PistonBossState;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[0xC];
    ApeObj *object;                     /* 0x4C */
    char pad_50[4];
    PistonBossParams *params;           /* 0x54 */
    PistonBossState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                 /* 0x64 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int name, const MATRIX4 *matrix, unsigned char group);
extern Moby *Lvl04PistonGrunt_Spawn__FP7MATRIX4Ui(MATRIX4 *matrix, unsigned int name);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void SetVisible__6ApeObjbT1(ApeObj *object, int visible, int a);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

static __inline__ void SetVec4(VEC4 *out, const VEC3 *v, float w)
{
    CopyVec((VEC3 *)out, v);
    out->w = w;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

void Lvl04PistonBoss_Spawn__FP7MATRIX4ffffffffP5CurveffUcfP4MobyP7Triggerb(MATRIX4 *matrix, float a, float b,
    float c, float d, float e, float f, float g, float h, Curve *curve, float i, float j, unsigned char k,
    float l, Moby *other, void *trigger, int alternate)
{
    unsigned int name;
    Moby *self;

    if (curve == 0) {
        name = alternate ? 0x4B4A7BDC : 0x57A74B87;
    } else {
        name = 0xDB4D7709;
        SetVec4(&matrix->row[3], (const VEC3 *)&curve->points[0], 1.0f);
    }
    self = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xDB4D7709, name, matrix, 0);
    if (self != 0) {
        PistonBossParams *params = self->params;
        PistonBossState *state = self->state;
        MATRIX4 turned;

        Negate((VEC3 *)&turned.row[2], (const VEC3 *)&matrix->row[2]);
        Negate((VEC3 *)&turned.row[0], (const VEC3 *)&matrix->row[0]);
        CopyVec((VEC3 *)&turned.row[1], (const VEC3 *)&matrix->row[1]);
        CopyVec((VEC3 *)&turned.row[3], (const VEC3 *)&matrix->row[3]);
        turned.row[0].w = 0.0f;
        turned.row[1].w = 0.0f;
        turned.row[2].w = 0.0f;
        turned.row[3].w = 1.0f;
        params->other = Lvl04PistonGrunt_Spawn__FP7MATRIX4Ui(&turned, name);
        if (params->other == 0) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        CopyMatrix(&state->otherStart, &params->other->matrix);
        CopyVec((VEC3 *)&params->other->matrix.row[3], &state->highStart);
        state->field_ED = 1;
        params->halfGap = a;
        params->field_34 = l;
        params->field_30 = k;
        params->field_38 = other;
        params->trigger = trigger;
        params->field_31 = alternate;
        params->field_1C = h * 25.0f;
        params->field_18 = g * 25.0f;
        params->field_04 = b * 25.0f;
        params->field_08 = 1.0f / (c * 25.0f);
        params->field_0C = 1.0f / (d * 25.0f);
        params->field_28 = i * (1.0f / 25.0f);
        params->field_10 = e;
        params->field_14 = f * 25.0f;
        state->field_E0 = params->field_14 != 0.0f ? params->field_10 / params->field_14 : 0.0f;
        if (params->trigger != 0) {
            self->flags |= 0x20;
            params->other->flags |= 0x20;
            if (params->other->object != 0)
                SetVisible__6ApeObjbT1(params->other->object, 0, 0);
        }
        if (curve != 0) {
            unsigned char last;

            params->curve = curve;
            AddScaled(&state->lowStart, (const VEC3 *)&curve->points[0], (const VEC3 *)&self->matrix.row[2], -params->halfGap);
            AddScaled(&state->highStart, (const VEC3 *)&params->curve->points[0], (const VEC3 *)&self->matrix.row[2], params->halfGap);
            last = params->curve->numPoints - 1;
            AddScaled(&state->lowEnd, (const VEC3 *)&params->curve->points[last], (const VEC3 *)&self->matrix.row[2], -params->halfGap);
            AddScaled(&state->highEnd, (const VEC3 *)&params->curve->points[last], (const VEC3 *)&self->matrix.row[2], params->halfGap);
            CopyVec((VEC3 *)&self->matrix.row[3], &state->lowStart);
            CopyVec((VEC3 *)&params->other->matrix.row[3], &state->highStart);
        } else {
            AddScaled(&state->lowStart, (const VEC3 *)&matrix->row[3], (const VEC3 *)&self->matrix.row[2], -params->halfGap);
            AddScaled(&state->highStart, (const VEC3 *)&matrix->row[3], (const VEC3 *)&self->matrix.row[2], params->halfGap);
            AddScaled(&state->lowEnd, (const VEC3 *)&matrix->row[3], (const VEC3 *)&self->matrix.row[2], -params->halfGap);
            AddScaled(&state->highEnd, (const VEC3 *)&matrix->row[3], (const VEC3 *)&self->matrix.row[2], params->halfGap);
            CopyVec((VEC3 *)&self->matrix.row[3], &state->lowStart);
            CopyVec((VEC3 *)&params->other->matrix.row[3], &state->highStart);
        }
        SetObjectMatrix(params->other->object, &params->other->matrix);
    }
}
