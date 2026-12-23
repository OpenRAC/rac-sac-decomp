/* PlasmaWhip_ModifyJointsCB__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the tip joint of the plasma whip with its current length and the level of the gadget.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x30];
    VEC3 scale;                             /* 0x30 */
} APEGDE_BoneComponent;

typedef struct PlasmaWhipState {
    void *player;                           /* 0x000 */
    unsigned int unk_004_0 : 3;             /* 0x004 */
    unsigned int scaleJoints : 1;
    unsigned int unk_004_4 : 28;
    char pad_008[0x528];
    float scale;                            /* 0x530 */
} PlasmaWhipState;

typedef struct Moby {
    char pad_00[0x58];
    PlasmaWhipState *state;                 /* 0x58 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                              /* 0x5C */
} GadgetData;

extern float D_L03_002D7988[];

extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void SetScale__20APEGDE_BoneComponentR4VEC3(APEGDE_BoneComponent *self, VEC3 *scale);

static __inline__ void ScaleVec3(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void PlasmaWhip_ModifyJointsCB__FP4Moby(Moby *moby)
{
    PlasmaWhipState *state = moby->state;

    if (state->scaleJoints) {
        APEGDE_BoneComponent *bone = ANIM_GetBoneComponents__FPC4MobyUi(moby, 2);

        ScaleVec3(&bone->scale, state->scale * D_L03_002D7988[GADGET_GetData__FUi(7)->level]);
        SetScale__20APEGDE_BoneComponentR4VEC3(bone, &bone->scale);
    }
}
