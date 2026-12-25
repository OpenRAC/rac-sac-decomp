/* OperaButterfly_ModifyJointsCallback__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the state machine change the joints, then keeps the root bone of the animation
 * at the object's origin.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/ModifyJointsCallback__19OperaButterflyEnterP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct ButterflyContent {
    char pad_00[0x38];
    StateMachine machine;           /* 0x38 */
} ButterflyContent;

typedef struct Moby {
    char pad_00[0x58];
    ButterflyContent *content;      /* 0x58 */
} Moby;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                       /* 0x14 */
} APEGDE_BoneComponent;

extern VEC3 g_zeroVec3;

extern void ModifyJointsCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern void SetPos__20APEGDE_BoneComponentR4VEC3(APEGDE_BoneComponent *self, VEC3 *pos);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void OperaButterfly_ModifyJointsCallback__FP4Moby(Moby *self)
{
    APEGDE_BoneComponent *bone;
    VEC3 *pos;

    ModifyJointsCallback__12StateMachineP4Moby(&self->content->machine, self);
    bone = ANIM_GetBoneComponents__FPC4MobyUi(self, 0);
    pos = &bone->pos;
    CopyVec3(pos, &g_zeroVec3);
    SetPos__20APEGDE_BoneComponentR4VEC3(bone, pos);
}
