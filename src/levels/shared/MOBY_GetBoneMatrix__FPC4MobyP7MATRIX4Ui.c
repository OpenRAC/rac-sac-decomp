/* MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the matrix of one bone of the moby's skeleton to the output, or the
 * identity matrix when the moby has no skeleton. As in the retail code,
 * the w of each row is stored as zero and then stored again with its final value.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;

typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct Bone {
    char pad_00[8];
    AMtx *matrix;                           /* 0x08 */
    int field_0C;
} Bone;

typedef struct Skeleton {
    char pad_00[0x30];
    Bone *bones;                            /* 0x30 */
} Skeleton;

typedef struct ObjVtbl {
    char pad_00[0x38];
    short skeletonDelta;                    /* 0x38 */
    short skeletonIndex;
    Skeleton *(*getSkeleton)(void *self);   /* 0x3C */
} ObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    ObjVtbl *vtbl;                          /* 0x0C */
} ApeObj;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;                         /* 0x4C */
} Moby;

extern const MATRIX4 g_identityMatrix;

static __inline__ Skeleton *GetSkeleton(ApeObj *obj)
{
    return obj->vtbl->getSkeleton((char *)obj + obj->vtbl->skeletonDelta);
}

static __inline__ const Bone *GetBone(const Skeleton *skeleton, unsigned int bone)
{
    return &skeleton->bones[bone];
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    dst->row[0] = src->row[0];
    dst->row[1] = src->row[1];
    dst->row[2] = src->row[2];
    dst->row[3] = src->row[3];
}

static __inline__ void SetRow(VEC4 *dst, const AVec3 *src)
{
    dst->x = ((const VEC4 *)src)->x;
    dst->y = ((const VEC4 *)src)->y;
    dst->z = ((const VEC4 *)src)->z;
    dst->w = 0.0f;
}

static __inline__ void SetMatrix(MATRIX4 *dst, const AMtx *src)
{
    SetRow(&dst->row[0], &src->row[0]);
    SetRow(&dst->row[1], &src->row[1]);
    SetRow(&dst->row[2], &src->row[2]);
    SetRow(&dst->row[3], &src->row[3]);
    dst->row[0].w = 0.0f;
    dst->row[1].w = 0.0f;
    dst->row[2].w = 0.0f;
    dst->row[3].w = 1.0f;
}

void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *self, MATRIX4 *out, unsigned int bone)
{
    if (self->object != 0 && GetSkeleton(self->object) != 0) {
        AMtx matrix;

        CopyMatrix(&matrix, GetBone(GetSkeleton(self->object), bone)->matrix);
        SetMatrix(out, &matrix);
    } else {
        *out = g_identityMatrix;
    }
}
