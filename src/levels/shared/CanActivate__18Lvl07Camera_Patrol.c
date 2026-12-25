/* CanActivate__18Lvl07Camera_Patrol -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the camera can patrol: only while its alert level is zero.
 */

typedef struct AlertData {
    char pad_00[0x10];
    int level;                          /* 0x10 */
} AlertData;

typedef struct Moby Moby;

typedef struct CameraPvars {
    char pad_00[0x38];
    Moby *bottom;                       /* 0x38 */
} CameraPvars;

struct Moby {
    char pad_00[0x54];
    CameraPvars *params;                /* 0x54 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;
    StateMachine *machine;              /* 0x04 */
} State;

extern AlertData *Lvl07CameraBottom_GetAlertData__FP4Moby(Moby *moby);

int CanActivate__18Lvl07Camera_Patrol(State *self)
{
    return Lvl07CameraBottom_GetAlertData__FP4Moby(self->machine->moby->params->bottom)->level == 0;
}
