/* Begin__18NefJumpFromChamber -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the jump out of the chamber: takes the player out of the first person
 * view, clears the progress of the jump, changes the flags of the boss and of the
 * player, and gives the camera back to the matrix that the boss parameters name.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int abilities;                 /* 0x264 */
    char pad_268[0x444];
    unsigned int flags_6AC;                 /* 0x6AC */
} PLAYER;

typedef struct NefariousParams {
    char pad_00[0x40];
    void *cameraMoby;                       /* 0x40 */
} NefariousParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    NefariousParams *params;                /* 0x54 */
    char pad_58[0xC];
    int flags;                              /* 0x64 */
} Moby;

/* What the jump keeps between two frames. */
typedef struct JumpMemory {
    float progress;                         /* 0x00 */
    unsigned char jumping;                  /* 0x04 */
    unsigned char finished;                 /* 0x05 */
    char pad_06[2];
    VEC3 start;                             /* 0x08 */
    float startHeight;                      /* 0x14 */
    float time;                             /* 0x18 */
} JumpMemory;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpMemory *memory;                     /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NefJumpFromChamber {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NefJumpFromChamber;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *pos, float *target, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *(*fn)(float *, float *, int, void *), void *arg);

void Begin__18NefJumpFromChamber(NefJumpFromChamber *self)
{
    PLAYER *player = g_pActivePlayer.player;
    JumpMemory *memory;
    Moby *moby;
    NefariousParams *params;

    player->flags_6AC |= 0x20;
    if (FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        FIRSTPERSON_ExitState__FP6PLAYERb(player, 1);
    }
    memory = self->machine->memory;
    moby = self->machine->moby;
    params = moby->params;
    memory->jumping = 0;
    memory->finished = 0;
    memory->progress = 0.0f;
    memory->startHeight = self->machine->moby->pos.y;
    memory->time = 0.0f;
    moby->flags |= 0x40000;
    moby->flags &= ~0x20;
    g_pActivePlayer.player->abilities &= ~0x8000;
    CONTROLLER_SetActiveContext__FUi(0);
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->cameraMoby);
}
