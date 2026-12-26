/* Transform__8ApeAABoxRC8ApeAABoxRC4AMtx -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the box to the smallest one that contains the eight corners of another box moved by a
 * matrix. The retail code first runs an empty loop over the eight corners. It stores every minimum and
 * maximum in a temporary, and the box itself after each corner, and reads none of them back. The corners
 * are built without setting their fourth component.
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

static __inline__ vfreg EeVuMin(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmini.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ vfreg EeVuMax(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmax.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

struct Vector : public AVec3 {
    Vector() {}

    void Set(float newX, float newY, float newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct ApeAABox {
    AVec3 lo;
    AVec3 hi;
};

extern "C" AVec3 *Mul__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);

static inline void Copy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static inline void SetMin(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuMin(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static inline void SetMax(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuMax(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static inline void Include(ApeAABox *box, const AVec3 *point)
{
    SetMin(&box->lo, &box->lo, point);
    SetMax(&box->hi, &box->hi, point);
}

/* One corner: the flags choose the high side of the box along each axis. */
static inline void SetCorner(Vector *corner, const AVec3 *lo, const AVec3 *hi, bool highX, bool highY, bool highZ)
{
    corner->Set(highX ? hi->x : lo->x, highY ? hi->y : lo->y, highZ ? hi->z : lo->z);
}

extern "C" void Transform__8ApeAABoxRC8ApeAABoxRC4AMtx(ApeAABox *self, const ApeAABox *box, const AMtx *mtx)
{
    Vector corner[8];
    ApeAABox result;

    SetCorner(&corner[0], &box->lo, &box->hi, false, false, false);
    SetCorner(&corner[1], &box->lo, &box->hi, false, false, true);
    SetCorner(&corner[2], &box->lo, &box->hi, false, true, false);
    SetCorner(&corner[3], &box->lo, &box->hi, false, true, true);
    SetCorner(&corner[4], &box->lo, &box->hi, true, false, false);
    SetCorner(&corner[5], &box->lo, &box->hi, true, false, true);
    SetCorner(&corner[6], &box->lo, &box->hi, true, true, false);
    SetCorner(&corner[7], &box->lo, &box->hi, true, true, true);

    Mul__5AVec3RC4AMtx(&corner[0], mtx);
    Mul__5AVec3RC4AMtx(&corner[1], mtx);
    Mul__5AVec3RC4AMtx(&corner[2], mtx);
    Mul__5AVec3RC4AMtx(&corner[3], mtx);
    Mul__5AVec3RC4AMtx(&corner[4], mtx);
    Mul__5AVec3RC4AMtx(&corner[5], mtx);
    Mul__5AVec3RC4AMtx(&corner[6], mtx);
    Mul__5AVec3RC4AMtx(&corner[7], mtx);

    Copy(&result.lo, &corner[0]);
    Copy(&result.hi, &corner[0]);
    Include(&result, &corner[1]);
    Include(&result, &corner[2]);
    Include(&result, &corner[3]);
    Include(&result, &corner[4]);
    Include(&result, &corner[5]);
    Include(&result, &corner[6]);
    Include(&result, &corner[7]);

    Copy(&self->lo, &result.lo);
    Copy(&self->hi, &result.hi);
}
