/* Sync__6ApeObjbT1 -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the world matrix and the bounding spheres of an object up to date after a change, then
 * does the same for its children. For a mirrored object the retail code also stores the turned axis
 * in a temporary on the stack that it never reads, and copies the first axis into the local matrix
 * before the turned one replaces it.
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

typedef struct ApeSphere {
    float x, y, z;                      /* 0x00 */
    float radius;                       /* 0x0C */
} __attribute__((aligned(16))) ApeSphere;

typedef struct ApeGeom {
    char pad_00[0x30];
    AVec3 center;                       /* 0x30 */
} ApeGeom;

typedef struct ApeGeomSet {
    char pad_00[4];
    ApeGeom *geom;                      /* 0x04 */
} ApeGeomSet;

typedef struct ApeSkeleton {
    char pad_00[0x10];
    ApeSphere sphere;                   /* 0x10 */
    char pad_20[0xE];
    unsigned char sphereDelay;           /* 0x2E */
    char pad_2F;
    ApeGeomSet *geoms;                  /* 0x30 */
} ApeSkeleton;

struct ApeObj;

typedef struct ApeObjVTable {
    char pad_00[0x20];
    short onSyncOffset;                 /* 0x20 */
    short onSyncIndex;                  /* 0x22 */
    void (*onSync)(void *self, int moved); /* 0x24 */
    char pad_28[0x10];
    short getSkeletonOffset;            /* 0x38 */
    short getSkeletonIndex;             /* 0x3A */
    ApeSkeleton *(*getSkeleton)(void *self); /* 0x3C */
} ApeObjVTable;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjVTable *vtable;               /* 0x0C */
    AMtx mtx;                           /* 0x10 */
    AMtx world;                         /* 0x50 */
    AVec3 scale;                        /* 0x90 */
    unsigned long long flags;           /* 0xA0, the low half is the address of the animation matrix */
    char pad_A8[0x28];
    ApeSphere localSphere;              /* 0xD0 */
    ApeSphere sphere;                   /* 0xE0 */
    char pad_F0[8];
    struct ApeObj *next;                /* 0xF8 */
    struct ApeObj *children;            /* 0xFC */
} ApeObj;

extern unsigned char D_FE_00225409;
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);
extern ApeSphere *CalcBSphere__6ApeObj(ApeObj *self);
extern void CalcBSphere__11ApeSkeletonR9ApeSphere(ApeSkeleton *self, ApeSphere *out);
extern void Transform__9ApeSphereRC4AMtxb(ApeSphere *self, const AMtx *mtx, int scaled);
extern AVec3 *Mul__5AVec3RC5AVec3RC4AMtx(AVec3 *out, const AVec3 *v, const AMtx *mtx);
extern void Translate__9ApeSphereRC5AVec3(ApeSphere *self, const AVec3 *offset);
extern int SyncCB__6ApeObjR9ApeSphere(ApeObj *self, ApeSphere *sphere);
extern AMtx *PreScale__4AMtxRC5AVec3(AMtx *self, const AVec3 *scale);

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    Assign(&out->r[0], &in->r[0]);
    Assign(&out->r[1], &in->r[1]);
    Assign(&out->r[2], &in->r[2]);
    Assign(&out->r[3], &in->r[3]);
}

static __inline__ const AVec3 *Position(const ApeObj *self)
{
    return &self->world.r[3];
}

static __inline__ unsigned char IsDirty(const ApeObj *self)
{
    return (self->flags & 0x1000000000ULL) != 0;
}

static __inline__ unsigned char IsMirrored(const ApeObj *self)
{
    return (self->flags & 0x200000000ULL) != 0;
}

static __inline__ unsigned char IsScaled(const ApeObj *self)
{
    return (self->flags & 0x400000000ULL) != 0;
}

static __inline__ void CopySphere(ApeSphere *out, const ApeSphere *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->radius = in->radius;
}

static __inline__ float Max(float a, float b)
{
    return a - b >= 0.0f ? a : b;
}

/* Makes the sphere at least as large as another one and moves it there. */
static __inline__ void Grow(ApeSphere *s, const ApeSphere *o)
{
    s->radius = Max(o->radius, s->radius);
    s->x = o->x;
    s->y = o->y;
    s->z = o->z;
}

static __inline__ unsigned char Min(unsigned char a, unsigned char b)
{
    return a > b ? b : a;
}

/* Counts a delay down by one frame; tells whether it ran out, after starting it again. */
static __inline__ unsigned char CountDown(unsigned char *counter, unsigned char period, unsigned char frames)
{
    unsigned char step = period;
    int left;

    if (period == 0)
        return 1;
    step = Min(step, frames);
    left = *counter - step;
    if (left >= 0) {
        *counter = left;
        return 0;
    }
    *counter = period + left;
    return 1;
}

static __inline__ void UpdateFromSkeleton(ApeObj *self, ApeSkeleton *skeleton, const AMtx *world, int exact)
{
    ApeSphere sphere;

    if (CountDown(&skeleton->sphereDelay, D_FE_00225409, 1) || exact)
        CalcBSphere__11ApeSkeletonR9ApeSphere(skeleton, &sphere);
    else
        CopySphere(&sphere, &skeleton->sphere);
    Transform__9ApeSphereRC4AMtxb(&sphere, world, 0);
    Grow(&self->localSphere, &sphere);
}

static __inline__ void UpdateFromGeom(ApeObj *self, ApeSkeleton *skeleton, const AMtx *world)
{
    AVec3 center;

    Mul__5AVec3RC5AVec3RC4AMtx(&center, &skeleton->geoms->geom->center, world);
    Translate__9ApeSphereRC5AVec3(&self->localSphere, &center);
}

static __inline__ void MulAnimMatrix(ApeObj *self, AMtx *world, const AMtx *mtx)
{
    Mul__4AMtxRC4AMtxT1(world, (AMtx *)(int)self->flags, mtx);
    self->flags &= ~0x1000000000ULL;
}

/* Works out the world matrix; a mirrored object has its first axis turned round. */
static __inline__ void UpdateWorld(ApeObj *self, AMtx *world)
{
    if (IsMirrored(self)) {
        AMtx local;

        CopyMatrix(&local, &self->mtx);
        Scale(&local.r[0], &local.r[0], -1.0f);
        MulAnimMatrix(self, world, &local);
    } else {
        MulAnimMatrix(self, world, &self->mtx);
    }
}

void Sync__6ApeObjbT1(ApeObj *self, int unused, int exact)
{
    if (IsDirty(self)) {
        AMtx *world = &self->world;
        const AVec3 *position = Position(self);
        int x = (int)position->x;
        int y = (int)position->y;
        int z = (int)position->z;
        int moved;
        ApeSkeleton *skeleton;
        ApeObj *child;

        UpdateWorld(self, world);
        moved = 0;
        {
            int newX = (int)Position(self)->x;
            int newY = (int)Position(self)->y;
            int newZ = (int)Position(self)->z;

            if (x != newX || y != newY || z != newZ)
                moved = 1;
        }
        CalcBSphere__6ApeObj(self);
        skeleton = self->vtable->getSkeleton((char *)self + self->vtable->getSkeletonOffset);
        if (skeleton != 0) {
            if (self->flags & 0x4000000000ULL) {
                UpdateFromSkeleton(self, skeleton, world, exact);
            } else {
                UpdateFromGeom(self, skeleton, world);
            }
        }
        CopySphere(&self->sphere, &self->localSphere);
        for (child = self->children; child != 0; child = child->next)
            SyncCB__6ApeObjR9ApeSphere(child, &self->sphere);
        if (IsScaled(self))
            PreScale__4AMtxRC5AVec3(world, &self->scale);
        self->vtable->onSync((char *)self + self->vtable->onSyncOffset, moved);
        self->flags &= ~0x1000000000ULL;
    }
}
