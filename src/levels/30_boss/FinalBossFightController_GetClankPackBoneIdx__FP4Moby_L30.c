/* FinalBossFightController_GetClankPackBoneIdx__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps the final boss controller's mode to the Clank pack bone index; modes
 * other than the three known ones give zero.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VehicleChallengeLabelStart__Fi.c.
 */

struct FinalBossState {
    int pad_00;
    int mode_04;                /* 0x04 */
};

struct FinalBossMoby {
    unsigned char pad_00[0x58];
    struct FinalBossState *state_58;  /* 0x58 */
};

int FinalBossFightController_GetClankPackBoneIdx__FP4Moby(struct FinalBossMoby *self)
{
    switch (self->state_58->mode_04) {
    case 0:
        return 0x21;
    case 2:
        return 0x5;
    case 1:
        return 0x1C;
    default:
        return 0;
    }
}
