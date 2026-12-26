/* AddFace__17AglShadowMeshBasePUsUsb -- 1132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a triangle, with its normal and its edges, to the mesh that casts the shadow of an object,
 * unless the mesh already has a triangle with the same three corners. When the triangle is flipped
 * its corners are taken in the opposite order and its normal is turned round. The arrays of corners
 * are arrays of vectors with an empty constructor: the retail code also counts through them.
 * As in the retail code, the fourth components of the corners are never set, although the vector
 * instructions read them, and every result of a vector operator is also stored in a temporary that
 * is never read.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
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

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

class Vector : public AVec3 {
public:
    Vector() {}
    Vector(vfreg v) { EeVuStore(this, v); }
    Vector &operator=(const Vector &v)
    {
        EeVuStore(this, EeVuLoad(&v));
        return *this;
    }

    /* Copies three components and leaves the fourth. */
    void Set(const Vector &v)
    {
        float vx = v.x;
        float vy = v.y;
        float vz = v.z;

        x = vx;
        y = vy;
        z = vz;
    }
};

static inline Vector operator-(const Vector &a, const Vector &b)
{
    return Vector(EeVuSub(EeVuLoad(&a), EeVuLoad(&b)));
}

static inline Vector operator*(const Vector &a, float s)
{
    return Vector(EeVuMulX(EeVuLoad(&a), EeVuFromFloat(s)));
}

static inline Vector Cross(const Vector &a, const Vector &b)
{
    return Vector(EeVuCross(EeVuLoad(&a), EeVuLoad(&b)));
}

static inline float Dot(const Vector &a, const Vector &b)
{
    return EeDot3(a.x, a.y, a.z, b.x, b.y, b.z);
}

extern "C" AVec3 *__aml__5AVec3f(AVec3 *self, float scale);

static inline void Normalize(Vector &v)
{
    __aml__5AVec3f(&v, EeRsqrt(1.0f, Dot(v, v)));
}

struct Bool8 {
    unsigned char value;
};

static inline unsigned char NearlyEqual(float a, float b, float epsilon)
{
    if (!(EeAbs(a - b) < epsilon))
        return 0;
    return 1;
}

static inline unsigned char SameVector(const Vector &a, const Vector &b, float epsilon)
{
    Bool8 same;

    same.value = 0;
    if (NearlyEqual(a.x, b.x, epsilon) && NearlyEqual(a.y, b.y, epsilon) && NearlyEqual(a.z, b.z, epsilon))
        same.value = 1;
    return same.value;
}

struct AglShadowMeshBase {
    char pad_0000[0x8004];
    Vector *normals;                /* 0x8004 */
    char pad_8008[4];
    Vector *vertices;               /* 0x800C */
    char pad_8010[4];
    unsigned short *indices;        /* 0x8014 */
    unsigned short indexCount;      /* 0x8018 */
};

extern "C" void AddEdge__17AglShadowMeshBaseUcUc(AglShadowMeshBase *self, unsigned char start, unsigned char end);

extern "C" void AddFace__17AglShadowMeshBasePUsUsb(AglShadowMeshBase *self, unsigned short *face, unsigned short start, bool flipped)
{
    Vector corners[3];
    Vector others[3];

    for (unsigned char i = 0; i < 3; i++)
        corners[i].Set(self->vertices[face[start + i]]);

    for (unsigned short triangle = 0; triangle < self->indexCount; triangle += 3) {
        for (unsigned char i = 0; i < 3; i++)
            others[i].Set(self->vertices[self->indices[triangle + i]]);

        bool same = true;
        for (unsigned char i = 0; same && i < 3; i++) {
            bool found = false;

            for (unsigned char k = 0; k < 3; k++) {
                if (SameVector(corners[i], others[k], 0.00001f)) {
                    found = true;
                    break;
                }
            }
            same = same & found;
        }
        if (same)
            return;
    }

    if (!flipped) {
        self->indices[self->indexCount++] = face[start];
        self->indices[self->indexCount++] = face[start + 1];
        self->indices[self->indexCount++] = face[start + 2];
    } else {
        self->indices[self->indexCount++] = face[start + 2];
        self->indices[self->indexCount++] = face[start + 1];
        self->indices[self->indexCount++] = face[start];
    }

    if (self->normals != 0) {
        Vector a;
        Vector b;
        Vector normal;

        a = corners[0] - corners[1];
        b = corners[2] - corners[1];
        normal = Cross(a, b);
        if (flipped)
            normal = normal * -1.0f;
        Normalize(normal);
        self->normals[(self->indexCount - 3) / 3].Set(normal);
    }

    AddEdge__17AglShadowMeshBaseUcUc(self, 0, 1);
    AddEdge__17AglShadowMeshBaseUcUc(self, 1, 2);
    AddEdge__17AglShadowMeshBaseUcUc(self, 2, 0);
}
