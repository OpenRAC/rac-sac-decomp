/* KudzuEye_ModifyJointsCallback__FP4Moby -- 3820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the eye of the kudzu boss: towards the player, to its rest pose or slowly to directions that are
 * picked at random around the target of the game.
 *
 * As in the retail code, the half-way direction is stored twice, the third row of the matrix is copied and
 * the copy is overwritten before it is read, and three quaternions are set to the identity before they get
 * their real values. Some vectors are also stored in temporaries that nothing reads, and vectors are copied
 * whole although their fourth component is never set.
 *
 * The middle one of the three view vectors is never read or written; the retail frame has the place for
 * it.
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

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ vfreg EeVuNeg(vfreg a)
{
    vfreg r;

    __asm__("vsub.xyzw %0,$vf0,%1" : "=j"(r) : "j"(a));
    return r;
}

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

extern "C" AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct VEC3f { float x, y, z; } VEC3f;

/* A vector and a rotation of the engine: three numbers, for the second also w, in a quadword. */
typedef struct Vec { VEC3f v; } __attribute__((aligned(16))) Vec;

typedef struct AQuat { VEC3f v; float w; } __attribute__((aligned(16))) AQuat;

typedef struct Moby {
    VEC4 mtx[4];                    /* 0x00 */
    char pad_40[5];
    unsigned char state;            /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    void *content;                  /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct MATRIX3 { VEC3f row[3]; } MATRIX3;
typedef struct Range { float low, high; } Range;
typedef struct APEGDE_BoneComponent APEGDE_BoneComponent;

typedef struct KudzuEyeState {
    char pad_000[0xC8];
    QUAT yaw;                       /* 0x0C8 */
    char pad_0D8[0x24];
    QUAT pitch;                     /* 0x0FC */
    char pad_10C[0x68];
    VEC3f to;                       /* 0x174 */
    VEC3f from;                     /* 0x180 */
    char pad_18C[0xC];
    float speed;                    /* 0x198 */
} KudzuEyeState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
} PLAYER;

extern "C" Moby *D_L23_0020C574;
extern "C" const Range D_L23_00243A48;
extern "C" const Range D_L23_00243A50;
extern "C" const Range D_L23_00243A58;
extern "C" PLAYER *g_pActivePlayer;
extern "C" const VEC3f G_UpVector;
extern "C" const VEC3f G_AtVector;
extern "C" const VEC3f G_LeftVector;
extern "C" const AVec3 _10AVec3Const$ZERO;
extern "C" const AQuat _10AQuatConst$IDENT;
extern "C" QUAT gLastQuat;
extern "C" float sqrtf(float x);
extern "C" int rand(void);
extern "C" void MOBY_GetBoneToWorldMatrixFromComponents__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *m, unsigned int bone);

extern "C" void VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC318HintOrthogonalEnum(VEC3f *out, const MATRIX4 *m,
                                                                                 const VEC4 *v, int hint);

extern "C" AQuat *Normalize__5AQuat(AQuat *self);
extern "C" AMtx *__4AMtxRC5AQuatRC5AVec3(AMtx *self, const AQuat *rot, const AVec3 *pos);
extern "C" AQuat *__5AQuatRC4AMtx(AQuat *self, const AMtx *m);
extern "C" APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern "C" void SetRot__20APEGDE_BoneComponentR4QUAT(APEGDE_BoneComponent *self, QUAT *rot);
extern "C" void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *out, float angle, const VEC3f *axis);
extern "C" void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *out, const MATRIX3 *m);
extern "C" void Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(MATRIX4 *out, const QUAT *q);
extern "C" void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC4 *axis, float angle);
extern "C" void VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(MATRIX3 *out, const MATRIX3 *a, const MATRIX3 *b);
extern "C" void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3f *out, const VEC3f *v, const VEC3f *axis, float angle);
extern "C" int GAMETARGET_GetTargetPos__Fv(void);

static __inline__ void CopyVec(VEC3f *out, const VEC3f *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Normalize3(VEC3f *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (squared < 9.5367431640625e-07f)
        return;
    inverse = 1.0f / sqrtf(squared);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ void Cross3(VEC3f *out, const VEC3f *a, const VEC3f *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->z = z;
    out->y = y;
    out->x = x;
}

static __inline__ void SetVec(Vec *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void SetQuat(AQuat *q, float x, float y, float z, float w)
{
    q->v.x = x;
    q->v.y = y;
    q->v.z = z;
    q->w = w;
}

static __inline__ void CopyQuad(void *out, const void *a)
{
    *(u128 *)out = *(const u128 *)a;
}

static __inline__ float Dot(const Vec *a, const Vec *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ float InverseLength(const Vec *a)
{
    return EeRsqrt(1.0f, Dot(a, a));
}

static __inline__ void ScaleBy(Vec *a, float scale)
{
    __aml__5AVec3f((AVec3 *)a, scale);
}

static __inline__ void NormalizeVec(Vec *a)
{
    ScaleBy(a, InverseLength(a));
}

static __inline__ void SetSum(Vec *out, const Vec *a, const Vec *b)
{
    Vec t;

    EeVuStore(&t, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    CopyQuad(out, &t);
}

static __inline__ void SetCross(Vec *out, const Vec *a, const Vec *b)
{
    Vec t;

    EeVuStore(&t, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    CopyQuad(out, &t);
}

static __inline__ float Smooth(const float *from, const float *to, float t)
{
    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    return (*to - *from) * (t * t * -2.0f * t + t * t * 3.0f) + *from;
}

static __inline__ void SmoothVec(VEC3f *out, const VEC3f *from, const VEC3f *to, float t)
{
    out->x = Smooth(&from->x, &to->x, t);
    out->y = Smooth(&from->y, &to->y, t);
    out->z = Smooth(&from->z, &to->z, t);
}

static __inline__ float RandomIn(const Range *range)
{
    float low = range->low;
    float size = range->high - low;

    return low + size * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ float Length(const Vec *a)
{
    return EeSqrt(Dot(a, a));
}

/* The shortest turn from one direction to another. */
static __inline__ void SetArc(AQuat *q, const Vec *from, const Vec *to)
{
    Vec a;
    Vec b;
    Vec half;
    float w;

    CopyQuad(&a, from);
    CopyQuad(&b, to);
    NormalizeVec(&a);
    NormalizeVec(&b);
    CopyQuad(&half, &a);
    SetSum(&half, &b, &a);
    w = Dot(&a, &half);
    if (EeAbs(w) > 0.001f) {
        Vec axis;

        SetCross(&axis, &a, &b);
        SetQuat(q, axis.v.x, axis.v.y, axis.v.z, w);
        Normalize__5AQuat(q);
    } else if (a.v.x > a.v.y) {
        float length = EeSqrt(a.v.x * a.v.x + a.v.z * a.v.z);

        if (length < 0.0001f) {
            SetQuat(q, 0.0f, 0.0f, 0.0f, 1.0f);
        } else {
            length = 1.0f / length;
            SetQuat(q, -a.v.z * length, 0.0f, a.v.x * length, 0.0f);
        }
    } else {
        float length = EeSqrt(a.v.y * a.v.y + a.v.z * a.v.z);

        if (length < 0.0001f) {
            SetQuat(q, 0.0f, 0.0f, 0.0f, 1.0f);
        } else {
            length = 1.0f / length;
            SetQuat(q, 0.0f, a.v.z * length, -a.v.y * length, 0.0f);
        }
    }
}

static __inline__ void SetFromVec(Vec *out, const VEC3f *v)
{
    Vec t;

    SetVec(&t, v->x, v->y, v->z);
    CopyQuad(out, &t);
}

/* The opposite of a direction. */
static __inline__ void SetOpposite(Vec *out, const VEC3f *v)
{
    Vec a;
    Vec t;

    SetVec(&t, v->x, v->y, v->z);
    *(u128 *)&a = *(const u128 *)&t;
    EeVuStore(out, EeVuNeg(EeVuLoad(&a)));
}

static __inline__ void ClearQuat(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ QUAT ToQuat(const AQuat *q)
{
    QUAT out;
    QUAT *p = &out;

    ClearQuat(p);
    p->x = q->v.x;
    p->y = q->v.y;
    p->z = q->v.z;
    p->w = q->w;
    return out;
}

static __inline__ void Subtract(VEC3f *out, const VEC3f *a, const VEC3f *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AssignQuat(QUAT *out, QUAT q)
{
    *out = q;
}

static __inline__ void Turn(AQuat *rot, const VEC3f *up, const VEC3f *dir)
{
    Vec from;

    SetFromVec(&from, up);
    {
        Vec back;

        SetOpposite(&back, dir);
        SetArc(rot, &from, &back);
    }
}

static __inline__ void GetFacing(VEC3f *out, const QUAT *q)
{
    MATRIX4 m;

    Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(&m, q);
    CopyVec(out, (VEC3f *)&m.row[2]);
}

extern "C" void KudzuEye_ModifyJointsCallback__FP4Moby(Moby *self)
{
    KudzuEyeState *state = (KudzuEyeState *)D_L23_0020C574->content;

    if (self->state == 2) {
        Vec view[3];
        MATRIX4 bone;
        AQuat rot;

        MOBY_GetBoneToWorldMatrixFromComponents__FPC4MobyP7MATRIX4Ui(self, &bone, 3);
        CopyVec(&view[0].v, &G_UpVector);
        VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC318HintOrthogonalEnum(&view[2].v, &bone, &g_pActivePlayer->pos, 0);
        Normalize3(&view[2].v);
        Turn(&rot, &view[0].v, &view[2].v);
        {
            AMtx m;
            Vec side;
            Vec axis;

            __4AMtxRC5AQuatRC5AVec3(&m, &rot, &_10AVec3Const$ZERO);
            SetOpposite(&axis, &view[2].v);
            {
                Vec at;
                /* The retail code takes both addresses before the test and uses them after it. */
                Vec *n = &axis;
                Vec *s = &side;

                CopyQuad(&at, &m.r[2]);
                SetVec(&side, -axis.v.z, 0.0f, axis.v.x);
                axis.v.y += 1.0f;
                if (Length(&side) > 0.01f) {
                    SetCross(&at, &side, &axis);
                    SetCross(&side, &axis, &at);
                    NormalizeVec(&at);
                    ScaleBy(n, InverseLength(&axis));
                    ScaleBy(s, InverseLength(&side));
                    CopyQuad(&m.r[0], &side);
                    CopyQuad(&m.r[1], &axis);
                    CopyQuad(&m.r[2], &at);
                    {
                        AQuat q;

                        __5AQuatRC4AMtx(&q, &m);
                        {
                            QUAT none = ToQuat(&_10AQuatConst$IDENT);

                            state->yaw = none;
                        }
                        {
                            APEGDE_BoneComponent *component = ANIM_GetBoneComponents__FPC4MobyUi(self, 3);
                            QUAT out;

                            ClearQuat(&out);
                            AssignQuat(&out, ToQuat(&q));
                            SetRot__20APEGDE_BoneComponentR4QUAT(component, &out);
                        }
                        gLastQuat.x = q.v.x;
                        gLastQuat.y = q.v.y;
                        gLastQuat.z = q.v.z;
                        gLastQuat.w = q.w;
                    }
                }
            }
        }
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&state->pitch, -0.3f, &G_LeftVector);
    } else if (self->state == 6) {
        MATRIX3 m;
        MATRIX3 rot;

        CopyVec(&m.row[1], &G_LeftVector);
        CopyVec(&m.row[2], &G_UpVector);
        CopyVec(&m.row[0], &G_AtVector);
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rot, (const VEC4 *)&m.row[0], 0.65f);
        VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(&m, &m, &rot);
        Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&state->yaw, &m);
        if (self->phase == 0)
            Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&state->pitch, self->timer * 0.68f + -0.3f, &G_LeftVector);
        else
            Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&state->pitch, 0.38f, &G_LeftVector);
    } else if (self->state == 5) {
        self->timer += state->speed;
        if (self->timer >= 1.0f) {
            state->speed = RandomIn(&D_L23_00243A48);
            self->timer = 0.0f;
            if (self->phase == 0) {
                GetFacing(&state->from, &state->pitch);
            } else {
                CopyVec(&state->from, &state->to);
            }
            {
                MATRIX3 m;
                const VEC3f *target = (const VEC3f *)GAMETARGET_GetTargetPos__Fv();

                Subtract(&m.row[2], target, (VEC3f *)&self->mtx[3]);
                Normalize3(&m.row[2]);
                if (m.row[2].y > 0.99f)
                    Cross3(&m.row[0], &m.row[2], &G_AtVector);
                else
                    Cross3(&m.row[0], &G_UpVector, &m.row[2]);
                Normalize3(&m.row[0]);
                Cross3(&m.row[1], &m.row[2], &m.row[0]);
                VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&state->to, &m.row[2], &m.row[1], RandomIn(&D_L23_00243A50));
                VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&state->to, &state->to, &m.row[0], RandomIn(&D_L23_00243A58));
            }
        }
        {
            MATRIX3 m;

            SmoothVec(&m.row[2], &state->from, &state->to, self->timer);
            Normalize3(&m.row[2]);
            if (m.row[2].y > 0.99f)
                Cross3(&m.row[0], &m.row[2], &G_AtVector);
            else
                Cross3(&m.row[0], &G_UpVector, &m.row[2]);
            Normalize3(&m.row[0]);
            Cross3(&m.row[1], &m.row[2], &m.row[0]);
            Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&state->pitch, &m);
        }
    }
}
