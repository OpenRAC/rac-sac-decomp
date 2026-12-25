/* ANIM_ApplyBigHead__FP4Mobyf -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enlarges the moby's head bone and everything attached to it, from normal size
 * at 0 to 2.35 times at 1, and marks the object and its skeleton as scaled.
 */

typedef struct BoneInfo {
    char pad_00[0x64];
    short parent;               /* 0x64 */
} BoneInfo;

typedef struct Bone {
    BoneInfo *info;             /* 0x00 */
    char pad_04[0xC];
} Bone;

typedef struct ApeSkeleton {
    char pad_00[0x28];
    unsigned int size;          /* 0x28 */
    unsigned short boneCount;   /* 0x2C */
    unsigned char unk_2E;       /* 0x2E */
    unsigned char unk_2F_0 : 1; /* 0x2F */
    unsigned char hasScale : 1;
    Bone *bones;                /* 0x30 */
} __attribute__((aligned(8))) ApeSkeleton;

typedef struct VtEntry {
    short delta;                /* 0x00 */
    short index;                /* 0x02 */
    ApeSkeleton *(*fn)(void *self); /* 0x04 */
} VtEntry;

typedef struct ApeObj {
    char pad_00[0xC];
    VtEntry *vtable;            /* 0x0C */
} ApeObj;

typedef struct ObjHolder {
    char pad_00[0x70];
    struct ApeObj *object;      /* 0x70 */
} ObjHolder;

typedef struct Sub {
    ObjHolder *holder;          /* 0x00 */
} Sub;

typedef struct Moby {
    char pad_00[0x48];
    Sub *sub;                   /* 0x48 */
    ApeObj *object;             /* 0x4C */
} Moby;

#define GET_SKELETON(o) \
    ((o)->vtable[7].fn((char *)(o) + (o)->vtable[7].delta))

extern int ANIM_GetBigHeadBoneIndex__FP4Moby(Moby *moby);
extern void ANIM_ApplyBigHead_Recur__FPC4MobyP11ApeSkeletoniif(const Moby *moby,
    ApeSkeleton *skeleton, int first, int count, float scale);
extern void SetHasAnimScale__6ApeObjb(ApeObj *self, unsigned char hasScale);

static __inline__ void SetHasScale(ApeSkeleton *self, int hasScale)
{
    self->hasScale = hasScale;
}

void ANIM_ApplyBigHead__FP4Mobyf(Moby *moby, float amount)
{
    int bone = ANIM_GetBigHeadBoneIndex__FP4Moby(moby);

    if (bone != -1) {
        float scale = 1.0f + amount * (2.35f - 1.0f);
        ApeSkeleton *skeleton = GET_SKELETON(moby->object);

        ANIM_ApplyBigHead_Recur__FPC4MobyP11ApeSkeletoniif(moby, skeleton, bone,
            skeleton->boneCount, scale);
        SetHasAnimScale__6ApeObjb(moby->sub->holder->object, 1);
        SetHasScale(skeleton, 1);
    }
}
