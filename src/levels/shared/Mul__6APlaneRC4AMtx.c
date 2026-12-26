/* Mul__6APlaneRC4AMtx -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transforms the plane by a matrix: the normal is rotated, and the distance is computed again
 * from a point of the plane that was transformed too.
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

typedef struct APlane {
    float x;                    /* 0x00: normal */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float d;                    /* 0x0C */
} __attribute__((aligned(16))) APlane;

/* The assignment: the result is built in a temporary, then copied to out. The stored temporary is never
   read again, as in the retail code. */
static __inline__ void VecSetScaled(AVec3 *out, const AVec3 *a, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(a), EeVuFromFloat(scale)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *Mul33__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *vec, const AMtx *mtx);
extern AVec3 *Mul__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);

APlane *Mul__6APlaneRC4AMtx(APlane *self, const AMtx *mtx)
{
    AVec3 normal;
    AVec3 point;

    Mul33__5AVec3RC5AVec3RC4AMtx(&normal, (const AVec3 *)self, mtx);
    VecSetScaled(&point, (const AVec3 *)self, -self->d);
    Mul__5AVec3RC4AMtx(&point, mtx);
    self->x = normal.x;
    self->y = normal.y;
    self->z = normal.z;
    self->d = -VecDot(&point, &normal);
    return self;
}
