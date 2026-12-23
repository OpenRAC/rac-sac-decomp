/* LWANIM_GetBoneToLocalMatrix__FP8MATRIX43PC16GDE_SkeletonInfoPC18GDE_BoneComponentsiP15ApeGeomInstance -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the matrix of a bone by those of all its parents, which gives the
 * bone's matrix in the space of the instance.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct BoneInfo {
    char pad_00[0x64];
    short parent;                           /* 0x64 */
} BoneInfo;

typedef struct Bone {
    BoneInfo *info;                         /* 0x00 */
    MATRIX4 *matrix;                        /* 0x04 */
    char pad_08[8];
} Bone;

typedef struct Skeleton {
    char pad_00[0x30];
    Bone *bones;                            /* 0x30 */
} Skeleton;

typedef struct InstanceVtbl {
    char pad_00[0x38];
    short skeletonDelta;                    /* 0x38 */
    short skeletonIndex;
    Skeleton *(*getSkeleton)(void *self);   /* 0x3C */
} InstanceVtbl;

typedef struct ApeGeomInstance {
    char pad_00[0xC];
    InstanceVtbl *vtbl;                     /* 0x0C */
} ApeGeomInstance;

struct GDE_SkeletonInfo;
struct GDE_BoneComponents;

extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);

static __inline__ void CopyRow(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(MATRIX43 *out, const MATRIX4 *in)
{
    CopyRow(&out->row[0], &in->row[0]);
    CopyRow(&out->row[1], &in->row[1]);
    CopyRow(&out->row[2], &in->row[2]);
    CopyRow(&out->row[3], &in->row[3]);
}

static __inline__ Skeleton *GetSkeleton(ApeGeomInstance *inst)
{
    return inst->vtbl->getSkeleton((char *)inst + inst->vtbl->skeletonDelta);
}

static __inline__ Bone *BoneAt(Skeleton *skeleton, int index)
{
    return &skeleton->bones[index];
}

void LWANIM_GetBoneToLocalMatrix__FP8MATRIX43PC16GDE_SkeletonInfoPC18GDE_BoneComponentsiP15ApeGeomInstance(
    MATRIX43 *out, const struct GDE_SkeletonInfo *info, const struct GDE_BoneComponents *components, int bone,
    ApeGeomInstance *inst)
{
    if (inst != 0) {
        CopyMatrix(out, BoneAt(GetSkeleton(inst), bone)->matrix);
        while ((bone = BoneAt(GetSkeleton(inst), bone)->info->parent) != -1) {
            MATRIX43 parent;

            CopyMatrix(&parent, BoneAt(GetSkeleton(inst), bone)->matrix);
            MatrixMul__FP8MATRIX43PC8MATRIX43T1(out, out, &parent);
        }
    }
}
