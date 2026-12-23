/* Lvl04KingpinChaseEvent_Start__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the Kingpin chase intro: the camera follows the event's own matrix
 * and the player controls are switched off. If the intro has already been
 * shown, the event goes straight to its finished mode.
 */

typedef struct ChaseEventState {
    unsigned char introShown;       /* 0x00 */
} ChaseEventState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    ChaseEventState *state;         /* 0x58 */
} Moby;

extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

void Lvl04KingpinChaseEvent_Start__FP4Moby(Moby *self)
{
    if (self->state->introShown) {
        self->mode = 2;
    } else {
        self->mode = 1;
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
        CONTROLLER_SetActiveContext__FUi(0x200);
    }
}
