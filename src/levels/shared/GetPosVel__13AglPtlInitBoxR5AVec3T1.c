/* GetPosVel__13AglPtlInitBoxR5AVec3T1 -- 952 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a new particle a random place inside a box, and a velocity. The fourth component of the
 * random place is never set; it is multiplied and copied to the position with the others. The
 * retail code also stores both results in a stack temporary that it does not read again.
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

static __inline__ vfreg EeVuMul(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmul.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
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

static __inline__ void Mul(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuMul(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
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

typedef struct ApeRandom {
    int unk_00;                         /* 0x00 */
    unsigned int value;                 /* 0x04 */
    unsigned int seed;                  /* 0x08 */
} ApeRandom;

/* What the places that particles start from have in common: the speed along the up axis and the
   turn of the velocity about two axes, each a base and a random range. */
typedef struct AglPtlInit {
    char pad_00[8];
    float speed;                        /* 0x08 */
    float speedRange;                   /* 0x0C */
    unsigned char turned;               /* 0x10 */
    char pad_11[3];
    float angleX;                       /* 0x14 */
    float angleXRange;                  /* 0x18 */
    float angleZ;                       /* 0x1C */
    float angleZRange;                  /* 0x20 */
    float radius;                       /* 0x24 */
    char pad_28[8];
    AVec3 extents;                      /* 0x30 */
} AglPtlInit;

extern ApeRandom g_apeRandom;
extern const AVec3 _10AVec3Const$UNIT_Y;
extern float GetFloat32__9ApeRandomff(ApeRandom *self, float min, float max);
extern float GetFloat32U__9ApeRandom(ApeRandom *self);

/* A random number from -1 to 1. */
static __inline__ float GetSigned(ApeRandom *self)
{
    return GetFloat32__9ApeRandomff(self, -1.0f, 1.0f);
}

/* A random vector with each component from -1 to 1. */
static __inline__ void SetRandom(AVec3 *v)
{
    v->x = GetSigned(&g_apeRandom);
    v->y = GetSigned(&g_apeRandom);
    v->z = GetSigned(&g_apeRandom);
}

/* Turns a vector about the first axis by a random angle. */
static __inline__ void TurnX(const AglPtlInit *self, AVec3 *v)
{
    float angle = self->angleX + self->angleXRange * GetFloat32U__9ApeRandom(&g_apeRandom);

    if (angle != 0.0f) {
        float c;
        float s;
        float y;
        float z;

        angle = WrapAngle(angle);
        c = FastCos(angle);
        s = FastSin(angle);
        y = v->y;
        z = v->z;
        v->y = y * c - z * s;
        v->z = y * s + z * c;
    }
}

/* The same about the third axis. */
static __inline__ void TurnZ(const AglPtlInit *self, AVec3 *v)
{
    float angle = self->angleZ + self->angleZRange * GetFloat32U__9ApeRandom(&g_apeRandom);

    if (angle != 0.0f) {
        float c;
        float s;
        float x;
        float y;

        angle = WrapAngle(angle);
        c = FastCos(angle);
        s = FastSin(angle);
        x = v->x;
        y = v->y;
        v->x = x * c - y * s;
        v->y = x * s + y * c;
    }
}

static __inline__ float GetSpeed(const AglPtlInit *self)
{
    return self->speed - self->speedRange * GetFloat32U__9ApeRandom(&g_apeRandom);
}

/* Turns the velocity of a new particle, if this start is set to do so. */
static __inline__ void Turn(const AglPtlInit *self, AVec3 *velocity)
{
    if (self->turned) {
        TurnX(self, velocity);
        TurnZ(self, velocity);
    }
}

void GetPosVel__13AglPtlInitBoxR5AVec3T1(AglPtlInit *self, AVec3 *position, AVec3 *velocity)
{
    AVec3 place;

    SetRandom(&place);
    Mul(position, &place, &self->extents);
    Scale(velocity, &_10AVec3Const$UNIT_Y, GetSpeed(self));
    Turn(self, velocity);
}
