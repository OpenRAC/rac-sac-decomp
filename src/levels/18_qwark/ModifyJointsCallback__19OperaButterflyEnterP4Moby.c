/* ModifyJointsCallback__19OperaButterflyEnterP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the root bone of the animation at the object's origin.
 */

struct Moby;
typedef struct Moby Moby;

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                   /* 0x14 */
} APEGDE_BoneComponent;

extern VEC3 g_zeroVec3;

extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern void SetPos__20APEGDE_BoneComponentR4VEC3(APEGDE_BoneComponent *self, VEC3 *pos);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ModifyJointsCallback__19OperaButterflyEnterP4Moby(void *self, Moby *moby)
{
    APEGDE_BoneComponent *bone = ANIM_GetBoneComponents__FPC4MobyUi(moby, 0);
    VEC3 *pos = &bone->pos;

    CopyVec3(pos, &g_zeroVec3);
    SetPos__20APEGDE_BoneComponentR4VEC3(bone, pos);
}
