/* CalcBSphere__6ApeObj -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the bounding sphere of the object in the world, from the sphere of its geometry,
 * the largest component of its scale and its matrix. Returns the sphere.
 */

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

typedef struct ApeSphere {
    float x;                    /* 0x00: center */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float radius;               /* 0x0C */
} __attribute__((aligned(16))) ApeSphere;

static __inline__ void VecSetScaled(AVec3 *out, const AVec3 *a, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(a), EeVuFromFloat(scale)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct ApeObjDef {
    int unk_00[12];             /* 0x00 */
    ApeSphere sphere;           /* 0x30 */
} ApeObjDef;

typedef struct ApeObj {
    int unk_00[20];             /* 0x00 */
    AMtx ltm;                   /* 0x50 */
    AVec3 scale;                /* 0x90 */
    int unk_A0[11];             /* 0xA0 */
    ApeObjDef *def;             /* 0xCC */
    ApeSphere sphere;           /* 0xD0 */
} ApeObj;

extern AVec3 *Mul__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);

static __inline__ float Larger(float a, float b)
{
    return a - b >= 0.0f ? a : b;
}

static __inline__ float LargestComponent(const AVec3 *vec)
{
    float largest = Larger(vec->x, vec->y);

    largest = Larger(vec->z, largest);
    return largest;
}

static __inline__ void SetSphere(ApeSphere *sphere, const AVec3 *center, float radius)
{
    sphere->x = center->x;
    sphere->y = center->y;
    sphere->z = center->z;
    sphere->radius = radius;
}

ApeSphere *CalcBSphere__6ApeObj(ApeObj *self)
{
    ApeObjDef *def = self->def;

    if (def != 0) {
        float scale = LargestComponent(&self->scale);
        const ApeSphere *sphere = &def->sphere;
        AVec3 center;

        VecSetScaled(&center, (const AVec3 *)sphere, scale);
        Mul__5AVec3RC4AMtx(&center, &self->ltm);
        SetSphere(&self->sphere, &center, sphere->radius * scale);
    }
    return &self->sphere;
}
