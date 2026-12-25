/* MobyUtil_AimBoneLeft__FP4MobyP16ANIM_ManipulatorPC4VEC3 -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the bone of a manipulator so that its left axis points along the given
 * direction, with the world up vector as a guide.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct Moby Moby;

typedef struct ANIM_Manipulator {
    int unk_00;
    unsigned int bone;                      /* 0x04 */
    char pad_08[0xC];
    QUAT rotation;                          /* 0x14 */
} ANIM_Manipulator;

extern const VEC3 G_UpVector;
extern void MobyUtil_GetDesiredAimQuatLeftWorld__FP4MobyP4QUATPC4VEC3UiT2(Moby *moby, QUAT *q, const VEC3 *left, unsigned int bone, const VEC3 *up);

void MobyUtil_AimBoneLeft__FP4MobyP16ANIM_ManipulatorPC4VEC3(Moby *moby, ANIM_Manipulator *manipulator, const VEC3 *left)
{
    MobyUtil_GetDesiredAimQuatLeftWorld__FP4MobyP4QUATPC4VEC3UiT2(moby, &manipulator->rotation, left, manipulator->bone, &G_UpVector);
}
