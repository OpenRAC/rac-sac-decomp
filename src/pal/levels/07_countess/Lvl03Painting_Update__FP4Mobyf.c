/* Lvl03Painting_Update__FP4Mobyf -- 4984 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the painting that hides a saw: its frame swings open around the vertical axis while the picture tilts and
 * moves along z with the saw behind it, strikes the player unless the step was a good one, throws sparks for a
 * second, and swings shut again while the picture and the saw move back.
 *
 * As in the retail code, the end of a swing is tested twice, an easing that starts at zero still adds that zero,
 * the place of the saw is stored for the sparks and overwritten by the moved place before it is read, and the
 * fourth components of the matrix rows and of the scale copied to the render objects are never set. When a scale is
 * reset to one, the retail code still compares it with one to set the scale flag.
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

typedef struct Moby Moby;

typedef struct PaintingParams {
    Moby *painting;                     /* 0x00 */
    Moby *saw;                          /* 0x04 */
} PaintingParams;

typedef struct PaintingState {
    char pad_00[4];
    float closedZ;                      /* 0x04: place of the picture along z when it is shut */
    char pad_08[4];
    float damage;                       /* 0x0C */
} PaintingState;

struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[5];
    unsigned char mode;                 /* 0x45 */
    unsigned char phase;                /* 0x46 */
    char pad_47[5];
    ApeObj *object;                     /* 0x4C */
    char pad_50[4];
    PaintingParams *params;             /* 0x54 */
    PaintingState *state;               /* 0x58 */
    char pad_5C[0x14];
    float time;                         /* 0x70 */
};

typedef struct Player {
    char pad_00[0x278];
    float maxHealth;                    /* 0x278 */
} Player;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct SPARK_WedgeEmitter {
    MATRIX3 matrix;                     /* 0x00 */
    VEC3 pos;                           /* 0x24 */
    float field_30;                     /* 0x30 */
    float field_34;                     /* 0x34 */
    float field_38;                     /* 0x38 */
    float field_3C;                     /* 0x3C */
    float field_40;                     /* 0x40 */
    float field_44;                     /* 0x44 */
    const void *config;                 /* 0x48 */
} SPARK_WedgeEmitter;

extern Player *g_pActivePlayer;
extern const VEC3 G_LeftVector;
extern const VEC3 G_UpVector;
extern const VEC3 G_AtVector;
extern int D_L07_0025C004;
extern char D_L07_00299D40[];
extern float cosf(float x);
extern float floorf(float x);
extern float sqrtf(float x);
extern void Lvl03DanceController_DoStarsEffect__Fb(int bad);
extern void Lvl03Painting_SpinSaw__FP4Moby(Moby *self);

extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float amount, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *attacker, int force);

extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_ConstructRotXMat3__FP7MATRIX3f(MATRIX3 *m, float angle);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(MATRIX3 *out, const MATRIX3 *a, const MATRIX3 *b);

extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int system, const SPARK_WedgeEmitter *emitter, int count,
    float time, float timeStep);

static __inline__ void Negate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize3(VEC3 *out, const VEC3 *v)
{
    float lengthSq = LengthSq(v);
    float length;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        length = sqrtf(lengthSq);
        Scale(out, v, 1.0f / length);
    }
}

/* Eases from a to b as t goes from 0 to 1. */
static __inline__ float SmoothStep(float t, const float *a, const float *b)
{
    float square;

    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    square = t * t;
    return (*b - *a) * (square * -2.0f * t + square * 3.0f) + *a;
}

static __inline__ float Ease(float a, float b, float t)
{
    return SmoothStep(t, &a, &b);
}

static __inline__ Bool IsZero(float a)
{
    Bool result;

    result.value = __builtin_fabsf(a) <= 0.00001f;
    return result;
}

/* Moves a time on by one step and eases a value along it. Returns 1 at the end. */
static __inline__ unsigned char Swing(float *out, float *time, float step, float a, float b)
{
    *time += step;
    if (*time > 1.0f)
        *time = 1.0f;
    *out = SmoothStep(*time, &a, &b);
    if (IsZero(*time - 1.0f).value)
        return 1;
    return 0;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * (1.0f / (2.0f * 3.14159274f)) + 0.5f) * (2.0f * 3.14159274f);
}

/* Turns the frame of the painting around the vertical axis. */
static __inline__ void Turn(Moby *self, float angle)
{
    float cosine;
    float sine;

    angle = WrapAngle(angle);
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    self->matrix.row[2].x = sine;
    self->matrix.row[2].z = cosine;
    self->matrix.row[1].x = -cosine;
    self->matrix.row[1].z = sine;
}

static __inline__ void PlaceMoby(Moby *moby)
{
    SetObjectMatrix(moby->object, &moby->matrix);
}

/* Tilts the picture around its own axis, with the saw behind it. */
static __inline__ void Hang(Moby *painting, Moby *saw, float tilt)
{
    MATRIX3 turn;

    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&turn, (const VEC3 *)&painting->matrix.row[2], tilt);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3((VEC3 *)&painting->matrix.row[1], &turn, &G_LeftVector);
    Cross((VEC3 *)&painting->matrix.row[0], (const VEC3 *)&painting->matrix.row[1],
        (const VEC3 *)&painting->matrix.row[2]);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3((VEC3 *)&saw->matrix.row[1], &turn, &G_LeftVector);
    Cross((VEC3 *)&saw->matrix.row[2], (const VEC3 *)&saw->matrix.row[0], (const VEC3 *)&saw->matrix.row[1]);
    Normalize3((VEC3 *)&saw->matrix.row[2], (const VEC3 *)&saw->matrix.row[2]);
    Cross((VEC3 *)&saw->matrix.row[0], (const VEC3 *)&saw->matrix.row[1], (const VEC3 *)&saw->matrix.row[2]);
    Normalize3((VEC3 *)&saw->matrix.row[0], (const VEC3 *)&saw->matrix.row[0]);
}

void Lvl03Painting_Update__FP4Mobyf(Moby *self, float dt)
{
    PaintingParams *params = self->params;
    PaintingState *state = self->state;

    if (self->mode != 0) {
        if (self->mode == 1) {
            if (self->phase == 0) {
                Moby *painting;
                Moby *saw;
                float angle;
                float time;
                float tilt;

                if (Swing(&angle, &self->time, 0.06f, 0.0f, -2.44346118f)) {
                    if (IsZero(state->damage).value) {
                        Lvl03DanceController_DoStarsEffect__Fb(0);
                    } else {
                        PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                            g_pActivePlayer->maxHealth * state->damage, 0, 1, &self->matrix.row[3], 0, self, 0);
                        Lvl03DanceController_DoStarsEffect__Fb(1);
                    }
                    self->mode = 2;
                    self->time = 0.0f;
                    time = 1.0f;
                } else {
                    time = self->time;
                }
                Turn(self, angle + -0.5f * 3.14159274f);
                tilt = Ease(0.0f, 0.5f * 3.14159274f, time);
                painting = params->painting;
                saw = params->saw;
                Hang(painting, saw, tilt);
                {
                    float openZ = state->closedZ - 2.45f;

                    painting->matrix.row[3].z = SmoothStep(time, &state->closedZ, &openZ);
                }
                saw->matrix.row[3].z = painting->matrix.row[3].z + -1.78f;
            }
        } else if (self->mode == 2) {
            SPARK_WedgeEmitter sparks;
            MATRIX3 tilt;

            self->time += 1.0f / 25.0f;
            Lvl03Painting_SpinSaw__FP4Moby(self);
            sparks.config = D_L07_00299D40;
            CopyVec(&sparks.matrix.row[0], &G_UpVector);
            CopyVec(&sparks.matrix.row[2], &G_AtVector);
            Negate(&sparks.matrix.row[1], &G_LeftVector);
            CopyVec(&sparks.pos, (const VEC3 *)&params->saw->matrix.row[3]);
            AddTo(&sparks.pos, (const VEC3 *)&params->painting->matrix.row[2], 0.25f);
            VEC_ConstructRotXMat3__FP7MATRIX3f(&tilt, 0.25f);
            VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(&sparks.matrix, &sparks.matrix, &tilt);
            sparks.field_38 = 0.17453294f;
            sparks.field_30 = 0.05f;
            sparks.field_34 = 0.1f;
            sparks.field_3C = 0.0f;
            sparks.field_40 = self->matrix.row[3].y;
            sparks.field_44 = 1.0f;
            EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L07_0025C004, &sparks, 5, 0.0f, 0.0f);
            if (self->time >= 1.0f) {
                self->mode = 3;
                self->time = 0.0f;
            }
        } else if (self->mode == 3) {
            Moby *painting;
            Moby *saw;
            float angle;
            float time;

            if (Swing(&angle, &self->time, 0.06f, -2.44346118f, 0.0f)) {
                self->mode = 0;
                self->time = 0.0f;
                time = 1.0f;
            } else {
                time = self->time;
            }
            Turn(self, angle + -0.5f * 3.14159274f);
            painting = params->painting;
            saw = params->saw;
            {
                float openZ = state->closedZ - 2.45f;

                painting->matrix.row[3].z = SmoothStep(time, &openZ, &state->closedZ);
            }
            saw->matrix.row[3].z = painting->matrix.row[3].z + -1.78f;
        }
    }
    PlaceMoby(params->painting);
    PlaceMoby(params->saw);
}
