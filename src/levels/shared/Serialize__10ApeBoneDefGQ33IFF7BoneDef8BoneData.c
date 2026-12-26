/* Serialize__10ApeBoneDefGQ33IFF7BoneDef8BoneData -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the definition of a bone: its name, and the inverse of the matrix made from two of its
 * axes and its position. The bone gets no parent yet. The fourth components of the first, third and
 * fourth matrix rows are copied without being set, as in the retail code.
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

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecSet(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VecFromFloats(AVec3 *out, const float *value)
{
    VecSet(out, value[0], value[1], value[2]);
}

/* The vector operators build their result in a temporary and assign it; the retail code stores each
   copy, though it reads none of the temporaries again. */
static __inline__ void VecComputeCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    VecCopy(out, &result);
}

static __inline__ void VecCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    VecComputeCross(&result, a, b);
    VecCopy(out, &result);
}

/* BoneData is 0x4C bytes long. */
typedef struct BoneData {
    int hash;                   /* 0x00 */
    int unk_04;                 /* 0x04 */
    float axisX[3];             /* 0x08 */
    float axisZ[3];             /* 0x14 */
    float position[3];          /* 0x20 */
    char name[32];              /* 0x2C */
} BoneData;

typedef struct ApeBoneDef {
    AMtx inverse;               /* 0x00 */
    int hash;                   /* 0x40 */
    char name[32];              /* 0x44 */
    short parent;               /* 0x64 */
} ApeBoneDef;

extern char *StrncpyTerm__9ApeStringPcPCci(char *out, const char *text, int size);
extern AMtx *Inv__4AMtxRC4AMtx(AMtx *self, const AMtx *mtx);

static __inline__ void SetAxisY(AVec3 *out, const BoneData *data)
{
    AVec3 z;
    AVec3 x;

    VecFromFloats(&z, data->axisZ);
    VecFromFloats(&x, data->axisX);
    VecCross(out, &z, &x);
}

static __inline__ void SetBoneMatrix(AMtx *out, const BoneData *data, const AVec3 *y)
{
    AVec3 x;
    AVec3 z;
    AVec3 position;

    VecFromFloats(&x, data->axisX);
    VecFromFloats(&z, data->axisZ);
    VecFromFloats(&position, data->position);
    VecCopy(&out->r[0], &x);
    VecCopy(&out->r[1], y);
    VecCopy(&out->r[2], &z);
    VecCopy(&out->r[3], &position);
}

void Serialize__10ApeBoneDefGQ33IFF7BoneDef8BoneData(ApeBoneDef *self, BoneData data)
{
    AVec3 y;

    StrncpyTerm__9ApeStringPcPCci(self->name, data.name, 32);
    self->hash = data.hash;
    SetAxisY(&y, &data);
    {
        AMtx mtx;

        SetBoneMatrix(&mtx, &data, &y);
        Inv__4AMtxRC4AMtx(&self->inverse, &mtx);
    }
    self->parent = -1;
}
