/* MOBY_SetBoneLocalPos__FPC4MobyP4VEC3Ui -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the local position of one bone of an object that has a skeleton.
 * The retail code asks for the skeleton twice, for the test and for the use, and copies a
 * whole four-word row whose last word is not set; both are kept.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef union AVec3 {
    struct {
        float x, y, z, w;
    } f;
    u128 q;
} AVec3;

typedef struct AMtx {
    AVec3 row[3];                       /* 0x00 */
    AVec3 pos;                          /* 0x30 */
} AMtx;

typedef struct ApeSkeleton {
    char pad_00[0x34];
    AMtx *localMtx;                     /* 0x34 */
} ApeSkeleton;

struct ApeObj;

typedef struct ApeObjVtbl {
    char pad_00[0x38];
    short skeletonDelta;                /* 0x38 */
    short skeletonIndex;
    ApeSkeleton *(*getSkeleton)(void *);    /* 0x3C */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    ApeObjVtbl *vtbl;                   /* 0x0C */
} ApeObj;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;                     /* 0x4C */
} Moby;

extern void Sync__11ApeSkeleton(ApeSkeleton *self);

static __inline__ ApeSkeleton *GetSkeleton(ApeObj *object)
{
    return object->vtbl->getSkeleton((char *)object + object->vtbl->skeletonDelta);
}

static __inline__ void SetVec(AVec3 *out, float x, float y, float z)
{
    out->f.x = x;
    out->f.y = y;
    out->f.z = z;
}

static __inline__ AVec3 ToAVec3(const VEC3 *v)
{
    AVec3 out;

    SetVec(&out, v->x, v->y, v->z);
    return out;
}

void MOBY_SetBoneLocalPos__FPC4MobyP4VEC3Ui(const Moby *moby, VEC3 *pos, unsigned int bone)
{
    if (moby->object != 0 && GetSkeleton(moby->object) != 0) {
        ApeSkeleton *skeleton = GetSkeleton(moby->object);
        AMtx *mtx;

        Sync__11ApeSkeleton(skeleton);
        mtx = &skeleton->localMtx[bone];
        mtx->pos = ToAVec3(pos);
    }
}
