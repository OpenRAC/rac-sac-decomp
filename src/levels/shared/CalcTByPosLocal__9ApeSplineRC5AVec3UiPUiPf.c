/* CalcTByPosLocal__9ApeSplineRC5AVec3UiPUiPf -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the parameter of the point of the spline that is nearest to a position, searching
 * from a knot. The segment and the distance are given back too when they are asked for.
 */

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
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

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

typedef struct SplineKnot {
    AVec3 position;             /* 0x00 */
    AVec3 tangentIn;            /* 0x10 */
    AVec3 tangentOut;           /* 0x20 */
    float parameter;            /* 0x30 */
} SplineKnot;                   /* 0x40 bytes */

typedef struct ApeSpline {
    int unk_00[8];              /* 0x00 */
    unsigned int closed : 1;    /* 0x20 */
    unsigned int unk_20 : 15;
    unsigned int count : 16;    /* 0x22 */
    SplineKnot *knots;          /* 0x24 */
    float length;               /* 0x28 */
    int unk_2C;                 /* 0x2C */
} ApeSpline;

extern float CalcTByPosSubset__9ApeSplineRC5AVec3UiUiPUiPf(const ApeSpline *self, const AVec3 *position, unsigned int first,
    unsigned int last, unsigned int *segment, float *distance);

static __inline__ float KnotDistanceSquared(const ApeSpline *self, unsigned int knot, const AVec3 *position)
{
    AVec3 offset;

    VecDifference(&offset, &self->knots[knot].position, position);
    return VecDot(&offset, &offset);
}

float CalcTByPosLocal__9ApeSplineRC5AVec3UiPUiPf(const ApeSpline *self, const AVec3 *position, unsigned int start,
    unsigned int *segment, float *distance)
{
    unsigned int first;
    unsigned int nearest;
    float nearestSquared;
    unsigned int i;
    int j;

    first = start;
    if (first >= self->count - 1) {
        first = self->count - 1;
    }
    nearestSquared = KnotDistanceSquared(self, first, position);
    nearest = first;
    i = nearest + 1;
    for (;;) {
        float squared;

        if (i >= self->count) {
            if (!self->closed) {
                break;
            }
            i = 0;
        }
        if (i == first) {
            break;
        }
        squared = KnotDistanceSquared(self, i, position);
        if (!(squared < nearestSquared)) {
            break;
        }
        nearest = i;
        nearestSquared = squared;
        i = nearest + 1;
    }
    j = first - 1;
    for (;;) {
        float squared;

        if (j < 0) {
            if (!self->closed) {
                break;
            }
            j = self->count - 1;
        }
        if (j == first) {
            break;
        }
        squared = KnotDistanceSquared(self, j, position);
        if (!(squared < nearestSquared)) {
            break;
        }
        nearest = j;
        nearestSquared = squared;
        j = nearest - 1;
    }
    if (!self->closed || (nearest != 0 && nearest < self->count - 1)) {
        return CalcTByPosSubset__9ApeSplineRC5AVec3UiUiPUiPf(self, position, nearest - 1,
            nearest + 1 <= self->count - 1 ? nearest + 1 : self->count - 1, segment, distance);
    }
    {
        unsigned int firstSegment;
        float firstDistance;
        unsigned int lastSegment;
        float lastDistance;
        float firstParameter = CalcTByPosSubset__9ApeSplineRC5AVec3UiUiPUiPf(self, position, 0, 1, &firstSegment, &firstDistance);
        float lastParameter = CalcTByPosSubset__9ApeSplineRC5AVec3UiUiPUiPf(self, position, self->count - 2, self->count - 1, &lastSegment, &lastDistance);

        if (firstDistance <= lastDistance) {
            if (segment != 0) {
                *segment = firstSegment;
            }
            if (distance != 0) {
                *distance = firstDistance;
            }
            return firstParameter;
        }
        if (segment != 0) {
            *segment = lastSegment;
        }
        if (distance != 0) {
            *distance = lastDistance;
        }
        return lastParameter;
    }
}
