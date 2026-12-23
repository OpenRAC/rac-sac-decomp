/* ModifyJointsCallback__19ExpatState_EngagingP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the aim joint towards the target while the state is in phase 3 or 4.
 */

typedef struct VEC3 VEC3;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct ExpatData {
    char pad_00[0xB0];
    QUAT aim; /* 0xB0 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x58];
    ExpatData *state; /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    VEC3 *target; /* 0x0C */
} StateMachine;

typedef struct ExpatState_Engaging {
    int unk_00;
    StateMachine *machine; /* 0x04 */
    char pad_08[0x1C];
    int phase; /* 0x24 */
} ExpatState_Engaging;

extern void ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3(Moby *moby, QUAT *aim, VEC3 *target);

void ModifyJointsCallback__19ExpatState_EngagingP4Moby(ExpatState_Engaging *self, Moby *moby)
{
    ExpatData *data = moby->state;

    if (self->phase == 3 || self->phase == 4) {
        ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3(moby, &data->aim, self->machine->target);
    }
}
