/* HoloDisguise_ModifyJointsCallback__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Holds the root bone at the origin for disguises that ask for it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct DisguiseInfo {
    char pad_00[0x48];
    unsigned char lockRoot;        /* 0x48 */
} DisguiseInfo;

typedef struct DisguiseState {
    DisguiseInfo *info;            /* 0x00 */
} DisguiseState;

typedef struct Moby {
    char pad_00[0x58];
    DisguiseState *state;          /* 0x58 */
} Moby;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                      /* 0x14 */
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

void HoloDisguise_ModifyJointsCallback__FP4Moby(Moby *self)
{
    APEGDE_BoneComponent *root;

    if (self->state->info->lockRoot) {
        root = ANIM_GetBoneComponents__FPC4MobyUi(self, 0);
        CopyVec3(&root->pos, &g_zeroVec3);
        SetPos__20APEGDE_BoneComponentR4VEC3(root, &root->pos);
    }
}
