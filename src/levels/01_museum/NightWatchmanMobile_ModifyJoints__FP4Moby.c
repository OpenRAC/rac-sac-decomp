/* NightWatchmanMobile_ModifyJoints__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the joint-modify callback of the moby's state machine, then fetches
 * the elbow joint's bone-to-world matrix into a local scratch matrix.
 */

struct StateMachine;

struct Moby {
    char pad_00[0x58];
    char *machine;              /* 0x58: state machine block, callback at +0x94 */
};

typedef struct {
    float m[16];
} MATRIX4Local;

extern unsigned int g_nwsElbowJoint;
extern void ModifyJointsCallback__12StateMachineP4Moby(struct StateMachine *receiver, struct Moby *moby);
extern void MOBY_GetBoneToWorldMatrixFromComponents__FPC4MobyP7MATRIX4Ui(const struct Moby *moby,
                                                                        MATRIX4Local *out,
                                                                        unsigned int joint);

void NightWatchmanMobile_ModifyJoints__FP4Moby(struct Moby *self)
{
    MATRIX4Local mtx;

    ModifyJointsCallback__12StateMachineP4Moby((struct StateMachine *)(self->machine + 0x94), self);
    MOBY_GetBoneToWorldMatrixFromComponents__FPC4MobyP7MATRIX4Ui(self, &mtx, g_nwsElbowJoint);
}
