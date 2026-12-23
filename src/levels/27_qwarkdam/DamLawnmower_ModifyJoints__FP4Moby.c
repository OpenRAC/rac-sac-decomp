/* DamLawnmower_ModifyJoints__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shrinks the root bone of the lawnmower to 60 percent.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x30];
    VEC3 scale;                     /* 0x30 */
} APEGDE_BoneComponent;

extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const void *moby, unsigned int bone);
extern void SetScale__20APEGDE_BoneComponentR4VEC3(APEGDE_BoneComponent *self, VEC3 *scale);

void DamLawnmower_ModifyJoints__FP4Moby(void *self)
{
    APEGDE_BoneComponent *bone = ANIM_GetBoneComponents__FPC4MobyUi(self, 0);

    bone->scale.x = 0.6f;
    bone->scale.y = 0.6f;
    bone->scale.z = 0.6f;
    SetScale__20APEGDE_BoneComponentR4VEC3(bone, &bone->scale);
}
