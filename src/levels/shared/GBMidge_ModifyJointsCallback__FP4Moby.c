/* GBMidge_ModifyJointsCallback__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the midge's root bone its normal scale.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BoneComponent {
    char pad_00[0x30];
    VEC3 scale;                             /* 0x30 */
} BoneComponent;

struct Moby;

extern BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const struct Moby *moby, unsigned int bone);
extern void SetScale__20APEGDE_BoneComponentR4VEC3(BoneComponent *self, VEC3 *scale);

void GBMidge_ModifyJointsCallback__FP4Moby(struct Moby *self)
{
    BoneComponent *bone = ANIM_GetBoneComponents__FPC4MobyUi(self, 0);

    bone->scale.x = 1.0f;
    bone->scale.y = 1.0f;
    bone->scale.z = 1.0f;
    SetScale__20APEGDE_BoneComponentR4VEC3(bone, &bone->scale);
}
