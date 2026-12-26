/* BounceOffPlane__21AglSimplePtlContainerP12AglSimplePtlRC5AVec3RC6APlanef -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws a particle back from a plane: works out its present velocity, mirrors it at the plane, and
 * chooses the start position and start velocity that lead to the new path. The fourth component of
 * the mirrored velocity is never set, but the retail code calculates with it as with the others; its
 * results do not reach the particle. The retail code also stores every vector of the calculation on
 * the stack; most of these stores are overwritten or never read.
 */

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

typedef struct APlane {
    float x;                    /* 0x00: normal */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float d;                    /* 0x0C */
} __attribute__((aligned(16))) APlane;

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

/* The assignments: the result is built in a temporary, then copied to out. */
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

static __inline__ void VecSetScaled(AVec3 *out, const AVec3 *a, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(a), EeVuFromFloat(scale)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct AglSimplePtl {
    float x, y, z;                  /* 0x00 */
    float birth;                    /* 0x0C */
    AVec3 velocity;                 /* 0x10 */
} AglSimplePtl;

typedef struct AglForces {
    char pad_00[0x10];
    AVec3 gravity;                  /* 0x10 */
} AglForces;

typedef struct AglEmitProperties {
    char pad_00[0x60];
    AglForces *forces;              /* 0x60 */
} AglEmitProperties;

typedef struct AglSimplePtlContainer {
    char pad_00[0x10];
    AglEmitProperties *properties;  /* 0x10 */
    float time;                     /* 0x14 */
} AglSimplePtlContainer;

static __inline__ void SetPath(AglSimplePtl *particle, float x, float y, float z)
{
    particle->x = x;
    particle->y = y;
    particle->z = z;
}

static __inline__ void SetVelocity(AglSimplePtl *particle, float x, float y, float z)
{
    particle->velocity.x = x;
    particle->velocity.y = y;
    particle->velocity.z = z;
}

void BounceOffPlane__21AglSimplePtlContainerP12AglSimplePtlRC5AVec3RC6APlanef(AglSimplePtlContainer *self,
    AglSimplePtl *particle, const AVec3 *pos, const APlane *plane, float bounce)
{
    float age = self->time - particle->birth;
    AVec3 gravity;
    AVec3 before;

    VecCopy(&gravity, &self->properties->forces->gravity);
    VecSetScaled(&before, &gravity, age);
    VecSetSum(&before, &particle->velocity, &before);
    {
        float k = EeDot3(plane->x, plane->y, plane->z, before.x, before.y, before.z) * -2.0f;
        AVec3 after;

        after.x = before.x + plane->x * k;
        after.y = before.y + plane->y * k;
        after.z = before.z + plane->z * k;
        VecSetScaled(&after, &after, bounce);
        {
            AVec3 start;

            VecSetScaled(&start, &gravity, age);
            VecSetDifference(&start, &after, &start);
            SetVelocity(particle, start.x, start.y, start.z);
            {
                AVec3 moved;
                AVec3 fallen;
                AVec3 way;
                AVec3 place;

                VecSetScaled(&moved, &start, age);
                VecSetScaled(&fallen, &gravity, age * age * 0.5f);
                VecSetSum(&way, &moved, &fallen);
                VecSetDifference(&place, pos, &way);
                VecSetScaled(&moved, &after, 1.0f / 60.0f);
                VecSetSum(&place, &place, &moved);
                SetPath(particle, place.x, place.y, place.z);
            }
        }
    }
}
