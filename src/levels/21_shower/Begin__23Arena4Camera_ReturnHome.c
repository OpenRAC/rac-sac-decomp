/* Begin__23Arena4Camera_ReturnHome -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the camera's return home: clears the state data, aims the
 * navigation at the home position and puts the controlled moby in mode 1.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;       /* 0x34 */
} Navigate;

typedef struct CameraState {
    char pad_00[0x44];
    VEC3 homePos;           /* 0x44 */
} CameraState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;     /* 0x45 */
    char pad_46[0xE];
    Navigate *navigate;     /* 0x54 */
    CameraState *state;     /* 0x58 */
};

typedef struct StateData {
    int unk_00;
    int unk_04;
    int unk_08;
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;        /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct Arena4Camera_ReturnHome {
    int unk_00;
    StateMachine *machine;  /* 0x04 */
} Arena4Camera_ReturnHome;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

void Begin__23Arena4Camera_ReturnHome(Arena4Camera_ReturnHome *self)
{
    StateData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    CameraState *state = moby->state;

    data->unk_00 = 0;
    data->unk_04 = 0;
    data->unk_08 = 0;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &state->homePos, 1);
    navigate->controller->mode = 1;
}
