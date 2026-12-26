/* NapalmBubble_Spawn__FPC4VEC3T0P4Moby -- 2108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a napalm bubble on a surface. When the thing that was hit can carry it, the bubble notes
 * its place relative to that moby so that it can follow it. The retail code also sets the fourth
 * component of the right and forward axes to zero twice, and copies the matrix and the scale to
 * the model with fourth components that were never set. It builds the forward axis in a local
 * vector first, whose x, y and z it never reads back.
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

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

/* The rows by name, or the sixteen elements. */
typedef struct MATRIX4 {
    union {
        struct {
            Vec4 right;             /* 0x00 */
            Vec4 up;                /* 0x10 */
            Vec4 forward;           /* 0x20 */
            Vec4 pos;               /* 0x30 */
        } rows;
        float m[4][4];
    } u;
} MATRIX4;

/* Four rows of three floats without padding. */
typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct ApeDef {
    char pad_00[0x60];
    unsigned int typeId;            /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long long flags;       /* 0xA0 */
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
} ApeObj;

/* A flag kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ Bool8 IsNear(float a, float b, float tolerance)
{
    Bool8 near;

    near.value = EeAbs(a - b) < tolerance;
    return near;
}

static __inline__ Bool8 AVec3_IsNear(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool8 near;

    near.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value
        && IsNear(a->v.z, b->v.z, tolerance).value;
    return near;
}

static __inline__ void SetFlag(unsigned long long *flags, int bit, unsigned long long on)
{
    unsigned long long old = *flags;

    *flags = (old & ~(1ULL << bit)) | on << bit;
}

static __inline__ void Object_SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    SetFlag(&object->flags, 34, !AVec3_IsNear(&object->scale, &_10AVec3Const$ONE, 0.00001f).value);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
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

static __inline__ void Object_SetMatrix(ApeObj *object, const AMtx *mtx)
{
    CopyMatrix(&object->mtx, mtx);
    Dirty__6ApeObj(object);
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void AVec3_FromRow(AVec3 *v, const float *row)
{
    AVec3_Set(v, row[0], row[1], row[2]);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->row[i];
}

/* A plain matrix as an aligned one. */
static __inline__ void AMtx_FromMatrix4(AMtx *m, const MATRIX4 *src)
{
    AVec3_FromRow(Row(m, 0), src->u.m[0]);
    AVec3_FromRow(Row(m, 1), src->u.m[1]);
    AVec3_FromRow(Row(m, 2), src->u.m[2]);
    AVec3_FromRow(Row(m, 3), src->u.m[3]);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* Gives the model the matrix, its scale kept apart from its axes. */
static __inline__ void Object_SetScaledMatrix(ApeObj *object, const MATRIX4 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx tmp;
    int scaled = 0;

    AMtx_FromMatrix4(&tmp, src);
    CopyMatrix(&m, &tmp);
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
    if (scaled)
        Object_SetScale(object, &scale);
    else if (object->def->typeId == 0x6B11F90E)
        Object_SetScale(object, &_10AVec3Const$ONE);
    Object_SetMatrix(object, &m);
}

typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int nextForm;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

struct Moby {
    MATRIX4 mtx;                    /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    void *anim;                     /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    float alpha;                    /* 0x68 */
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[3];
    unsigned char glow;             /* 0x79 */
    char pad_7A;
    unsigned char section;          /* 0x7B */
    ApeObj *ownObject;              /* 0x7C */
};

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, int b);

/* Gives the model of a moby the matrix of the moby. */
static __inline__ void Moby_UpdateObject(Moby *moby)
{
    ApeObj *object = moby->object;

    if (object != 0)
        Object_SetScaledMatrix(object, &moby->mtx);
}

typedef struct AttachForm {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} AttachForm;

typedef struct AttachType {
    char pad_00[0x10];
    AttachForm *form;               /* 0x10 */
} AttachType;

typedef struct NapalmBubbleState {
    float size;                     /* 0x00 */
    Moby *target;                   /* 0x04 */
    MATRIX43 targetMtx;             /* 0x08 */
    MATRIX43 localMtx;              /* 0x38 */
    unsigned int sound;             /* 0x68 */
} NapalmBubbleState;

typedef struct BubbleLook {
    char pad_00[0x78];
    unsigned char shade;            /* 0x78 */
    unsigned char glow;             /* 0x79 */
} BubbleLook;

extern const VEC3 G_LeftVector;
extern const VEC3 G_UpVector;
extern const SOUND_ASSET_HANDLE D_L03_003DA708;
extern int rand(void);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int uid, const MATRIX4 *mtx, unsigned char flags);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const MATRIX4 *in, int hint);
extern void MatrixMul__FP8MATRIX43PC7MATRIX4T1(MATRIX43 *out, const MATRIX4 *a, const MATRIX4 *b);

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(Vec4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Unit(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (square < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(square);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const Vec4 *forward, const VEC3 *up)
{
    Copy(&m->u.rows.forward, forward);
    Cross(&m->u.rows.right, up, (const VEC3 *)&m->u.rows.forward);
    m->u.rows.right.w = 0.0f;
    Unit(&m->u.rows.right);
    Cross(&m->u.rows.up, (const VEC3 *)&m->u.rows.forward, (const VEC3 *)&m->u.rows.right);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->u.rows.right.w = 0.0f;
    m->u.rows.up.w = 0.0f;
    m->u.rows.forward.w = 0.0f;
    m->u.rows.pos.w = 1.0f;
}

static __inline__ float SquareLength(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ Bool8 IsUnit(const VEC3 *v)
{
    Bool8 r;

    r.value = __builtin_fabsf(SquareLength(v) - 1.0f) <= 1.0e-5f;
    return r;
}

Moby *NapalmBubble_Spawn__FPC4VEC3T0P4Moby(const VEC3 *pos, const VEC3 *normal, Moby *target)
{
    Vec4 forward;
    MATRIX4 m;
    Moby *self;

    Cross(&forward, &G_LeftVector, normal);
    forward.w = 0.0f;
    BuildBasis(&m, &forward, &G_UpVector);
    m.u.rows.pos.x = pos->x;
    m.u.rows.pos.y = pos->y;
    m.u.rows.pos.z = pos->z;
    SetAffine(&m);
    self = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x3448A16B, 0x3448A16B, &m, 0);
    if (self != 0) {
        NapalmBubbleState *state = self->state;

        ((BubbleLook *)self)->shade = rand() % 255;
        ((BubbleLook *)self)->glow = rand() % 255;
        state->size = 0.1f;
        self->mtx.u.m[0][0] = state->size;
        self->mtx.u.m[1][1] = state->size;
        self->mtx.u.m[2][2] = state->size;
        if (target != 0 && (((AttachType *)target->type)->form->flags & 8)
            && IsUnit((const VEC3 *)target->mtx.u.m[0]).value && IsUnit((const VEC3 *)target->mtx.u.m[1]).value
            && IsUnit((const VEC3 *)target->mtx.u.m[2]).value) {
            MATRIX4 inverse;

            state->target = target;
            VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&state->targetMtx, &target->mtx);
            VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, &state->target->mtx, 0);
            MatrixMul__FP8MATRIX43PC7MATRIX4T1(&state->localMtx, &self->mtx, &inverse);
        } else {
            state->target = 0;
        }
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA708, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        Moby_UpdateObject(self);
    }
    return self;
}
