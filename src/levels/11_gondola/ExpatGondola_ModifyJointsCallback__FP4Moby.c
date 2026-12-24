/* ExpatGondola_ModifyJointsCallback__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the state machine modify the joints, then moves the shoulder aim
 * towards its target like a damped spring.
 */

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x30];
} StateMachine;

typedef struct ExpatGondolaContent {
    char pad_00[0x28];
    StateMachine machine;           /* 0x28 */
    char pad_58[0x64];
    QUAT shoulder;                  /* 0xBC */
    char pad_CC[0x10];
    QUAT shoulderTarget;            /* 0xDC */
    float shoulderSpeed;            /* 0xEC */
} ExpatGondolaContent;

struct Moby {
    char pad_00[0x58];
    ExpatGondolaContent *content; /* 0x58 */
};

typedef struct FireShoulderInfo {
    char pad_00[0x4C];
    float strength;                 /* 0x4C */
    float damping;                  /* 0x50 */
} FireShoulderInfo;

extern void ModifyJointsCallback__12StateMachineP4Moby(StateMachine *machine, Moby *moby);
extern FireShoulderInfo *ExpatShared_GetFireShoulderInfo__Fv(void);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed,
    const QUAT *target, float strength, float damping);

void ExpatGondola_ModifyJointsCallback__FP4Moby(Moby *self)
{
    ExpatGondolaContent *content = self->content;

    ModifyJointsCallback__12StateMachineP4Moby(&content->machine, self);
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&content->shoulder, &content->shoulderSpeed,
        &content->shoulderTarget, ExpatShared_GetFireShoulderInfo__Fv()->strength,
        ExpatShared_GetFireShoulderInfo__Fv()->damping);
}
