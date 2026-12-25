/* ExpatGuard_ModifyJointsCallback__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the active state move the joints, then swings the guard's aim towards its target
 * rotation with the spring of the fire shoulder.
 */

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct StateMachine {
    char pad_00[0x90];
} StateMachine;

typedef struct GuardData {
    char pad_00[0x28];
    StateMachine machine;           /* 0x28 */
    QUAT aim;                       /* 0xB8 */
    char pad_C8[0x10];
    QUAT aimTarget;                 /* 0xD8 */
    float aimSpeed;                 /* 0xE8 */
} GuardData;

typedef struct Moby {
    char pad_00[0x58];
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct FireShoulderInfo {
    char pad_00[0x4C];
    float strength;                 /* 0x4C */
    float damping;                  /* 0x50 */
} FireShoulderInfo;

extern void ModifyJointsCallback__12StateMachineP4Moby(StateMachine *machine, Moby *moby);
extern const FireShoulderInfo *ExpatShared_GetFireShoulderInfo__Fv(void);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target,
                                                     float strength, float damping);

void ExpatGuard_ModifyJointsCallback__FP4Moby(Moby *moby)
{
    GuardData *data = moby->data;

    ModifyJointsCallback__12StateMachineP4Moby(&data->machine, moby);
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&data->aim, &data->aimSpeed, &data->aimTarget,
                                             ExpatShared_GetFireShoulderInfo__Fv()->strength,
                                             ExpatShared_GetFireShoulderInfo__Fv()->damping);
}
