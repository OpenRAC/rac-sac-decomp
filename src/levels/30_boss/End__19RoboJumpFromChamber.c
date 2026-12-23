/* End__19RoboJumpFromChamber -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the jump out of the chamber: gives the controls and the camera back to the player
 * and clears the jump flags.
 */

typedef struct ChamberState {
    char pad_00[0xFF];
    unsigned char jumping;          /* 0xFF */
} ChamberState;

typedef struct Moby {
    char pad_00[0x58];
    ChamberState *state;            /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct RoboJumpFromChamber {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} RoboJumpFromChamber;

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int abilities;         /* 0x264 */
    char pad_268[0x6AC - 0x268];
    int unk_6AC;                    /* 0x6AC */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);

void End__19RoboJumpFromChamber(RoboJumpFromChamber *self)
{
    ChamberState *state = self->machine->moby->state;

    g_pActivePlayer->abilities |= 0x8000;
    CONTROLLER_SetActiveContext__FUi(2);
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
        (void *)CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    state->jumping = 0;
    g_pActivePlayer->unk_6AC &= ~0x20;
}
