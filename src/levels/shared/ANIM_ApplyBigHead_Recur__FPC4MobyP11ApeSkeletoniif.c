/* ANIM_ApplyBigHead_Recur__FPC4MobyP11ApeSkeletoniif -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales a bone evenly, then does the same for every later bone that has it as
 * its parent, down the whole chain.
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

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

struct Moby;
struct APEGDE_BoneComponent;

extern struct APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const struct Moby *moby, unsigned int bone);
extern void SetScale__20APEGDE_BoneComponentR4VEC3(struct APEGDE_BoneComponent *self, VEC3 *scale);

void ANIM_ApplyBigHead_Recur__FPC4MobyP11ApeSkeletoniif(const struct Moby *moby,
    ApeSkeleton *skeleton, int first, int count, float scale)
{
    int i;

    for (i = first; i < count; i++) {
        Bone *bone = &skeleton->bones[i];

        if (i == first) {
            struct APEGDE_BoneComponent *component = ANIM_GetBoneComponents__FPC4MobyUi(moby, i);
            VEC3 v;

            v.x = v.y = v.z = scale;
            SetScale__20APEGDE_BoneComponentR4VEC3(component, &v);
        } else if (bone->info->parent == first) {
            ANIM_ApplyBigHead_Recur__FPC4MobyP11ApeSkeletoniif(moby, skeleton, i, count, scale);
        }
    }
}
