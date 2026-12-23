/* ANIM_GetBoneMatrix__FPC4MobyUib -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the matrix of one bone of an object in a shared temporary matrix; it is
 * the identity when the object has no skeleton or no such bone.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct ApeSkeleton {
    char pad_00[0x2C];
    unsigned short boneCount;               /* 0x2C */
} ApeSkeleton;

typedef struct ApeObjVtbl {
    char pad_00[0x38];
    short skeletonDelta;                    /* 0x38 */
    short skeletonIndex;
    ApeSkeleton *(*getSkeleton)(void *self); /* 0x3C */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjVtbl *vtbl;                       /* 0x0C */
} ApeObj;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;                         /* 0x4C */
} Moby;

extern const MATRIX4 g_identityMatrix;
extern MATRIX4 g_tempBoneMatrix;
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);

static __inline__ ApeSkeleton *GetSkeleton(ApeObj *obj)
{
    return obj->vtbl->getSkeleton((char *)obj + obj->vtbl->skeletonDelta);
}

MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *self, unsigned int bone, unsigned char world)
{
    if (self->object != 0 && GetSkeleton(self->object) != 0) {
        if (bone >= GetSkeleton(self->object)->boneCount) {
            g_tempBoneMatrix = g_identityMatrix;
        } else {
            MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(self, &g_tempBoneMatrix, bone);
        }
    } else {
        g_tempBoneMatrix = g_identityMatrix;
    }
    return &g_tempBoneMatrix;
}
