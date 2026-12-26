/* UpdateWorldData__21ApePointMassBoneJoint -- 864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a bone so that it points from one mass point to the other: the smallest rotation that takes its
 * rest direction to the direction of the points, applied to its animated rotation. At the end the game
 * also turns the direction back by that rotation; it does not use the result.
 *
 * The direction is made one unit long and then assigned to itself, like the results of the two other
 * vector functions here. The two others leave a copy in the retail code; this one shows only in the
 * register of the address.
 *
 * The retail code also stores the results of the difference, the sum and the cross product in
 * temporaries on the stack that nothing reads, and in `half` a copy of the first direction, which the
 * sum replaces at once.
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

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ void VecSetDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

/* Cross product. */
static __inline__ void VecSetCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);

static __inline__ void VecNormalize(AVec3 *vec)
{
    __aml__5AVec3f(vec, EeRsqrt(1.0f, VecDot(vec, vec)));
}

typedef struct AQuat { float x, y, z, w; } __attribute__((aligned(16))) AQuat;
typedef struct ApePointMassPoint { char pad00[0x20]; AVec3 position; } ApePointMassPoint;
typedef struct ApeBone { char pad00[0x10]; AMtx local; } ApeBone;
typedef struct ApeSkeletonNode { char pad00[8]; const AMtx *world; } ApeSkeletonNode;

typedef struct ApePointMassBoneJoint {
    char pad00[0x10];
    AQuat rotation;                 /* 0x10 */
    char pad20[0x20];
    ApeBone *bone;                  /* 0x40 */
    ApeSkeletonNode *parent;        /* 0x44 */
    char pad48[4];
    ApePointMassPoint *a;           /* 0x4C */
    ApePointMassPoint *b;           /* 0x50 */
    char pad54[0xC];
    AVec3 direction;                /* 0x60 */
} ApePointMassBoneJoint;

extern const AVec3 _10AVec3Const$ZERO;
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *self, const AMtx *a, const AMtx *b);
extern AVec3 *Mul33__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);
extern AVec3 *InvMul33__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);
extern AQuat *Normalize__5AQuat(AQuat *self);
extern AQuat *__5AQuatRC4AMtx(AQuat *self, const AMtx *mtx);
extern AQuat *__ml__C5AQuatRC5AQuat(AQuat *out, const AQuat *self, const AQuat *b);
extern AMtx *__4AMtxRC5AQuatRC5AVec3(AMtx *self, const AQuat *q, const AVec3 *position);

static __inline__ void SetQuat(AQuat *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

static __inline__ void MulM(AMtx *q, const AMtx *a, const AMtx *b) { Mul__4AMtxRC4AMtxT1(q, a, b); }

static __inline__ void CopyQuat(AQuat *q, const AQuat *in)
{
    q->x = in->x;
    q->y = in->y;
    q->z = in->z;
    q->w = in->w;
}

/* Makes a vector one unit long and gives it back. */
static __inline__ AVec3 *Normalized(AVec3 *vec)
{
    VecNormalize(vec);
    return vec;
}

/* The smallest rotation that takes the first direction to the second. */
static __inline__ void SetBetween(AQuat *q, const AVec3 *from, const AVec3 *to)
{
    AVec3 a;
    AVec3 b;
    AVec3 half;
    float w;

    VecCopy(&a, from);
    VecCopy(&b, to);
    VecNormalize(&a);
    VecNormalize(&b);
    VecCopy(&half, &a);
    VecSetSum(&half, &b, &half);
    w = VecDot(&a, &half);
    if (EeAbs(w) > 0.001f) {
        AVec3 cross;

        VecSetCross(&cross, &a, &b);
        q->w = w;
        q->x = cross.x;
        q->y = cross.y;
        q->z = cross.z;
        Normalize__5AQuat(q);
    } else if (a.x > a.y) {
        float length = EeSqrt(a.x * a.x + a.z * a.z);

        if (length < 0.0001f) {
            SetQuat(q, 0.0f, 0.0f, 0.0f, 1.0f);
        } else {
            length = 1.0f / length;

            SetQuat(q, -a.z * length, 0.0f, a.x * length, 0.0f);
        }
    } else {
        float length = EeSqrt(a.y * a.y + a.z * a.z);

        if (length < 0.0001f) {
            SetQuat(q, 0.0f, 0.0f, 0.0f, 1.0f);
        } else {
            length = 1.0f / length;

            SetQuat(q, 0.0f, a.z * length, -a.y * length, 0.0f);
        }
    }
}

void UpdateWorldData__21ApePointMassBoneJoint(ApePointMassBoneJoint *self)
{
    AVec3 direction;

    VecCopy(&direction, &self->b->position);
    VecSetDifference(&direction, &self->a->position, &direction);
    VecCopy(&direction, Normalized(&direction));
    {
        AVec3 rest;
        AMtx world;
        AQuat turn;

        MulM(&world, self->parent->world, &self->bone->local);
        VecNormalize(&self->direction);
        VecCopy(&rest, &self->direction);
        VecCopy(&rest, Mul33__5AVec3RC4AMtx(&rest, &world));
        SetBetween(&turn, &rest, &direction);
        {
            AQuat current;

            __5AQuatRC4AMtx(&current, &world);
            {
                AQuat result;

                __ml__C5AQuatRC5AQuat(&result, &turn, &current);
                CopyQuat(&self->rotation, &result);
            }
        }
        {
            AVec3 v;
            AMtx mtx;

            VecCopy(&v, &direction);
            __4AMtxRC5AQuatRC5AVec3(&mtx, &turn, &_10AVec3Const$ZERO);
            VecCopy(&v, InvMul33__5AVec3RC4AMtx(&v, &mtx));
        }
    }
}
