/* ANIM_GetParentBoneIndex__FPC4MobyUib -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the index of a bone's parent in the moby's skeleton, 0 for a bone past
 * the end and -1 for a moby without a skeleton. The last argument is not used.
 * The object is asked for its skeleton again at each of the three uses.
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
    Bone *bones;                /* 0x30 */
} ApeSkeleton;

typedef struct VtEntry {
    short delta;                /* 0x00 */
    short index;                /* 0x02 */
    ApeSkeleton *(*fn)(void *self); /* 0x04 */
} VtEntry;

typedef struct ApeObj {
    char pad_00[0xC];
    VtEntry *vtable;            /* 0x0C */
} ApeObj;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;             /* 0x4C */
} Moby;

#define GET_SKELETON(o) \
    ((o)->vtable[7].fn((char *)(o) + (o)->vtable[7].delta))

static __inline__ Bone *GetBone(ApeSkeleton *self, unsigned int index)
{
    return &self->bones[index];
}

int ANIM_GetParentBoneIndex__FPC4MobyUib(const Moby *moby, unsigned int bone, unsigned char unused)
{
    if (moby->object != 0 && GET_SKELETON(moby->object) != 0) {
        if (bone >= GET_SKELETON(moby->object)->boneCount)
            return 0;
        return GetBone(GET_SKELETON(moby->object), bone)->info->parent;
    }
    return -1;
}
