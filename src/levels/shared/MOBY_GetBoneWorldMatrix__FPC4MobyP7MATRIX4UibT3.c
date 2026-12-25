/* MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3 -- 884 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the world matrix of a bone: the matrix of the bone, scaled by the bone, times the
 * matrix of the moby, optionally with its axes made unit length and with the scale of the
 * attached object applied. The identity matrix when there is no such bone.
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

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];               /* 0x00 */
} AMtx;

typedef struct Bone {
    int unk_00[2];              /* 0x00 */
    AMtx *matrix;               /* 0x08 */
    AVec3 *scale;               /* 0x0C */
} Bone;

typedef struct Skeleton {
    char pad_00[0x2C];
    unsigned short boneCount;   /* 0x2C */
    Bone *bones;                /* 0x30 */
} Skeleton;

typedef struct VtEntry {
    short delta;
    short index;
    Skeleton *(*fn)(void *self);
} VtEntry;

typedef struct Vtable {
    VtEntry entries[8];
} Vtable;

typedef struct ApeObj {
    char pad_00[0xC];
    Vtable *vtable;             /* 0x0C */
    char pad_10[0x80];
    float scale;                /* 0x90 */
} ApeObj;

typedef struct Moby {
    MATRIX4 mat;                /* 0x00 */
    char pad_40[0xC];
    ApeObj *object;             /* 0x4C */
} Moby;

extern MATRIX4 g_identityMatrix;
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern AMtx *PostScale__4AMtxf(AMtx *self, float scale);
extern AMtx *PreScale__4AMtxRC5AVec3(AMtx *self, const AVec3 *scale);
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *self, const AMtx *a, const AMtx *b);

#define GET_SKELETON(c) \
    ((c)->vtable->entries[7].fn((char *)(c) + (c)->vtable->entries[7].delta))

static __inline__ AVec3 *Row(const AMtx *self, int i)
{
    return (AVec3 *)&self->row[i];
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    Row(out, 0)->q = Row(in, 0)->q;
    Row(out, 1)->q = Row(in, 1)->q;
    Row(out, 2)->q = Row(in, 2)->q;
    Row(out, 3)->q = Row(in, 3)->q;
}

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void SetFrom(AVec3 *out, const VEC4 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix(AMtx *out, const MATRIX4 *in)
{
    SetFrom(Row(out, 0), &in->row[0]);
    SetFrom(Row(out, 1), &in->row[1]);
    SetFrom(Row(out, 2), &in->row[2]);
    SetFrom(Row(out, 3), &in->row[3]);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Unit(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

static __inline__ void CopyRow(VEC4 *out, const AVec3 *in)
{
    out->x = in->v.x;
    out->y = in->v.y;
    out->z = in->v.z;
    out->w = 0.0f;
}

static __inline__ void GetMatrix(MATRIX4 *out, const AMtx *in)
{
    CopyRow(&out->row[0], Row(in, 0));
    CopyRow(&out->row[1], Row(in, 1));
    CopyRow(&out->row[2], Row(in, 2));
    CopyRow(&out->row[3], Row(in, 3));
    out->row[0].w = 0.0f;
    out->row[1].w = 0.0f;
    out->row[2].w = 0.0f;
    out->row[3].w = 1.0f;
}

void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *self, MATRIX4 *out, unsigned int index, int scaled, int unit)
{
    if (self->object != 0 && GET_SKELETON(self->object) != 0 && index < GET_SKELETON(self->object)->boneCount) {
        Bone *bone = &GET_SKELETON(self->object)->bones[index];
        AMtx result;
        AMtx world;
        AMtx local;

        SetMatrix(&world, &self->mat);
        if (unit) {
            Unit(Row(&world, 0));
            Unit(Row(&world, 1));
            Unit(Row(&world, 2));
        }
        if (scaled) {
            PostScale__4AMtxf(&world, self->object->scale);
        }
        CopyMatrix(&local, bone->matrix);
        PreScale__4AMtxRC5AVec3(&local, bone->scale);
        Mul__4AMtxRC4AMtxT1(&result, &local, &world);
        GetMatrix(out, &result);
    } else {
        *out = g_identityMatrix;
    }
}
