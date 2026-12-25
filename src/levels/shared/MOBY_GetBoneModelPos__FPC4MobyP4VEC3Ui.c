/* MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the position of a bone in the space of the moby's model, or the zero
 * vector when the moby has no skeleton. The scale of the attached object is
 * applied to the three axis rows of the copied matrix only, so it does not change
 * the position; the result of that call is not used either.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    VEC3 v;
    u128 q;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

typedef struct Bone {
    char pad_00[8];
    AMtx *matrix;        /* 0x08 */
    AVec3 *scale;        /* 0x0C */
} Bone;

typedef struct Skeleton {
    char pad_00[0x2C];
    unsigned short boneCount; /* 0x2C */
    Bone *bones;         /* 0x30 */
} Skeleton;

typedef struct VtEntry {
    short delta;
    short index;
    Skeleton *(*fn)(void *self);
} VtEntry;

typedef struct Vtable {
    VtEntry entries[8];
} Vtable;

typedef struct Component {
    char pad_00[0xC];
    Vtable *vtable;      /* 0x0C */
    char pad_10[0x80];
    float scale;         /* 0x90 */
} Component;

typedef struct Moby {
    char pad_00[0x4C];
    Component *component; /* 0x4C */
} Moby;

extern const VEC3 g_zeroVec3;
extern AMtx *PostScale__4AMtxf(AMtx *self, float scale);

#define GET_SKELETON(c) \
    ((c)->vtable->entries[7].fn((char *)(c) + (c)->vtable->entries[7].delta))

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ AVec3 *Row(AMtx *self, int i)
{
    return &self->row[i];
}

static __inline__ void CopyMatrix(AMtx *out, AMtx *m)
{
    *Row(out, 0) = *Row(m, 0);
    *Row(out, 1) = *Row(m, 1);
    *Row(out, 2) = *Row(m, 2);
    *Row(out, 3) = *Row(m, 3);
}

void MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(const Moby *self, VEC3 *out, unsigned int bone)
{
    if (self->component != 0 && GET_SKELETON(self->component) != 0) {
        Bone *b = &GET_SKELETON(self->component)->bones[bone];
        AMtx mtx;

        CopyMatrix(&mtx, b->matrix);
        PostScale__4AMtxf(&mtx, self->component->scale);
        Copy(out, &Row(&mtx, 3)->v);
    } else {
        *out = g_zeroVec3;
    }
}
