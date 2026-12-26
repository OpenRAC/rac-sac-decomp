/* MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the matrix that turns by an angle about an axis, with sine and cosine approximated by
 * parabolas.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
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

static __inline__ vfreg EeVuNeg(vfreg a)
{
    vfreg r;

    __asm__("vsub.xyzw %0,$vf0,%1" : "=j"(r) : "j"(a));
    return r;
}

/* The vector operators build their result in a temporary and assign it. */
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

static __inline__ void Sub(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

static __inline__ void Negate(AVec3 *out, const AVec3 *a)
{
    AVec3 t;

    EeVuStore(&t, EeVuNeg(EeVuLoad(a)));
    Assign(out, &t);
}

static __inline__ void SetXYZ(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/* The angle brought into the range from -pi to pi. */
static __inline__ float WrapAngle(float a)
{
    float half = -3.14159265f;
    float wrapped;
    float turns;

    if (a >= 0.0f)
        half = 3.14159265f;
    wrapped = a + half;
    turns = wrapped * 0.159154943f;
    turns = (int)turns;
    wrapped -= turns * 6.28318531f;
    return wrapped - half;
}

/* Sine and cosine approximated by two parabolas. */
static __inline__ float FastSin(float a)
{
    float linear = 1.27323954f;
    float square = -0.4052847f;
    float magnitude = EeAbs(a);
    float y = a * linear + a * square * magnitude;
    float smooth = 0.225f;

    return y + smooth * (y * EeAbs(y) - y);
}

static __inline__ float FastCos(float a)
{
    a += 1.57079633f;
    if (a > 3.14159265f)
        a -= 6.28318531f;
    return FastSin(a);
}

static __inline__ void Clear(AVec3 *v)
{
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

AMtx *MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(AMtx *out, const AVec3 *axis, float angle)
{
    AVec3 part;
    AVec3 plus;
    AVec3 minus;
    float s;
    float c;

    angle = WrapAngle(angle);
    s = FastSin(angle);
    c = FastCos(angle);

    Scale(&part, axis, c);
    Sub(&part, axis, &part);
    Scale(&plus, axis, s);
    Negate(&minus, &plus);
    {
        AVec3 x;
        AVec3 y;
        AVec3 z;

        SetXYZ(&x, c, plus.z, minus.y);
        SetXYZ(&y, minus.z, c, plus.x);
        SetXYZ(&z, plus.y, minus.x, c);
        Scale(&out->r[0], &part, axis->x);
        Add(&out->r[0], &x, &out->r[0]);
        Scale(&out->r[1], &part, axis->y);
        Add(&out->r[1], &y, &out->r[1]);
        Scale(&out->r[2], &part, axis->z);
        Add(&out->r[2], &z, &out->r[2]);
        Clear(&out->r[3]);
    }
    return out;
}
