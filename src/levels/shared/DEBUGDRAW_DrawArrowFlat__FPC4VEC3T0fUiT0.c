/* DEBUGDRAW_DrawArrowFlat__FPC4VEC3T0fUiT0 -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out where a flat debug arrow ends, and its colour: the direction is flattened against a
 * normal, or against straight up when there is none, brought to the length and added to the start.
 * The flattening takes the dot product from every component, not along the normal. The drawing
 * itself is not in the retail code, which computes these values and never reads the results. The w
 * of the vectors is never set, and is copied and computed with the rest, as in the retail code.
 */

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

static __inline__ vfreg EeVuSubX(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsubx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The vector operators build their result in a temporary and assign it. The retail code also stores
   the temporaries of Scale, Add and Lower on the stack and never reads them back, and it stores the
   scaled direction, which the sum replaces before any read. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

static __inline__ void Scale(AVec3 *out, const AVec3 *a, float s)
{
    AVec3 t;

    EeVuStore(&t, EeVuMulX(EeVuLoad(a), EeVuFromFloat(s)));
    Assign(out, &t);
}

static __inline__ void Add(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

/* A number taken from every component. */
static __inline__ void Lower(AVec3 *out, const AVec3 *a, float amount)
{
    AVec3 t;

    EeVuStore(&t, EeVuSubX(EeVuLoad(a), EeVuFromFloat(amount)));
    Assign(out, &t);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

typedef struct VEC3 {
    float x, y, z;                      /* 0x00 */
} VEC3;

typedef struct ApeRGBA {
    unsigned char c[4];                 /* 0x00 */
} ApeRGBA;

extern void SetARGB__7ApeRGBAUi(ApeRGBA *self, unsigned int argb);

static __inline__ void FromVec3(AVec3 *out, const VEC3 *v)
{
    AVec3 t;
    float x = v->x;
    float y = v->y;
    float z = v->z;

    t.x = x;
    t.y = y;
    t.z = z;
    Assign(out, &t);
}

static __inline__ void SetXYZ(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void DEBUGDRAW_DrawArrowFlat__FPC4VEC3T0fUiT0(const VEC3 *start, const VEC3 *direction, float length, unsigned int argb, const VEC3 *normal)
{
    AVec3 from;

    FromVec3(&from, start);
    {
        AVec3 to;

        FromVec3(&to, direction);
        {
            AVec3 up;

            if (normal != 0)
                FromVec3(&up, normal);
            else
                SetXYZ(&up, 0.0f, 1.0f, 0.0f);
            Lower(&to, &to, Dot(&to, &up));
            Normalize(&to);
            Scale(&to, &to, length);
            Add(&to, &from, &to);
            {
                ApeRGBA color;

                SetARGB__7ApeRGBAUi(&color, argb);
            }
        }
    }
}
