/* CalcTByPos3Bezier__9ApeSplineP5AVec3RC5AVec3RfUi -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the parameter of the point of a curve that is nearest to a position, and its
 * distance. The curve is approximated by a number of straight lines. The retail code also stores
 * the steps of the vector computations in temporaries on the stack that it does not read again.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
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

/* Every component of a times the x component of s. */
static __inline__ vfreg EeVuMulX(vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(s));
    return r;
}

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

/* Every component of a times a float: one register holds the float, then the result. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void VecScaled(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
}

/* The in-place operator: the result is built in a temporary, then copied to vec. */
static __inline__ void VecScale(AVec3 *vec, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(vec), EeVuFromFloat(scale)));
    EeVuStore(vec, EeVuLoad(&result));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ float VecLength(const AVec3 *a)
{
    return EeSqrt(VecDot(a, a));
}

extern float D_FE_001306A4;              /* the largest float */
extern AVec3 *CalcPos3Bezier__9ApeSplineP5AVec3f(AVec3 *result, const AVec3 *control, float t);

static __inline__ void VecSetOffset(AVec3 *out, const AVec3 *a, vfreg b)
{
    AVec3 result;

    EeVuStore(&result, EeVuSub(EeVuLoad(a), b));
    VecCopy(out, &result);
}

float CalcTByPos3Bezier__9ApeSplineP5AVec3RC5AVec3RfUi(const AVec3 *control, const AVec3 *position, float *distance, unsigned int steps)
{
    AVec3 start;
    float nearestT = 0.0f;
    float nearest = D_FE_001306A4;
    float t = 0.0f;
    float step = 1.0f / steps;
    unsigned int i;

    VecCopy(&start, &control[0]);
    for (i = 0; i < steps; i++) {
        AVec3 end;
        AVec3 direction;
        vfreg startValue;
        vfreg endValue;
        float length;
        float next;

        if (i < steps - 1) {
            CalcPos3Bezier__9ApeSplineP5AVec3f(&end, control, t + step);
        } else {
            VecCopy(&end, &control[3]);
        }
        next = t + step;
        endValue = EeVuLoad(&end);
        startValue = EeVuLoad(&start);
        EeVuStore(&direction, EeVuSub(endValue, startValue));
        length = VecLength(&direction);
        if (length >= 0.00001f) {
            VecScale(&direction, 1.0f / length);
        }
        {
            AVec3 offset;
            float candidate;
            float candidateDistance;

            EeVuStore(&offset, EeVuSub(EeVuLoad(position), endValue));
            if (VecDot(&offset, &direction) < 0.0f) {
                float along;

                VecSetOffset(&offset, position, startValue);
                along = VecDot(&offset, &direction);
                if (along > 0.0f) {
                    AVec3 result;
                    AVec3 nearestPoint;
                    AVec3 scaled;

                    candidate = t + step * along / length;
                    VecScaled(&scaled, &direction, along);
                    EeVuStore(&nearestPoint, EeVuAdd(startValue, EeVuLoad(&scaled)));
                    VecDifference(&result, position, &nearestPoint);
                    VecCopy(&offset, &result);
                } else {
                    candidate = t;
                }
            } else {
                candidate = next;
            }
            candidateDistance = VecLength(&offset);
            if (candidateDistance < nearest) {
                nearest = candidateDistance;
                nearestT = candidate;
            }
        }
        VecCopy(&start, &end);
        t = next;
    }
    *distance = nearest;
    return nearestT;
}
