/* MOBY_GetBoneLocalPos__FPC4MobyP4VEC3Ui -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the position of a bone in the space of the moby, scaled like its object, or zero
 * when the moby has no skeleton.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];               /* 0x00 */
} AMtx;

typedef struct Bone {
    int unk_00;                 /* 0x00 */
    AMtx *matrix;               /* 0x04 */
    char pad_08[8];
} Bone;

typedef struct Skeleton {
    char pad_00[0x30];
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
    char pad_00[0x4C];
    ApeObj *object;             /* 0x4C */
} Moby;

extern VEC3 g_zeroVec3;
extern void PostScale__4AMtxf(AMtx *self, float scale);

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

static __inline__ void CopyVector(VEC3 *out, const AVec3 *in)
{
    out->x = in->v.x;
    out->y = in->v.y;
    out->z = in->v.z;
}

static __inline__ Bone *BoneAt(Skeleton *self, unsigned int i)
{
    return &self->bones[i];
}

void MOBY_GetBoneLocalPos__FPC4MobyP4VEC3Ui(const Moby *self, VEC3 *out, unsigned int bone)
{
    if (self->object != 0 && GET_SKELETON(self->object) != 0) {
        AMtx matrix;

        CopyMatrix(&matrix, BoneAt(GET_SKELETON(self->object), bone)->matrix);
        PostScale__4AMtxf(&matrix, self->object->scale);
        CopyVector(out, Row(&matrix, 3));
    } else {
        *out = g_zeroVec3;
    }
}
