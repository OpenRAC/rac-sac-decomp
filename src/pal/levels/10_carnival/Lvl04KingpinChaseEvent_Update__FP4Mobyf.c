/* Lvl04KingpinChaseEvent_Update__FP4Mobyf -- 176 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the Kingpin chase intro: after a second and a half the camera blends
 * back to the player camera, the controls return and the intro is marked as
 * shown.
 */

typedef struct ChaseEventState {
    unsigned char introShown;       /* 0x00 */
} ChaseEventState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    ChaseEventState *state;         /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                    /* 0x70 */
} Moby;

extern char D_L10_003B2A78[];

extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *fn, void *arg, const void *from, float speed, void *context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

void Lvl04KingpinChaseEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    ChaseEventState *state;

    if (self->mode == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 1.5f) {
            state = self->state;
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, self, -1.0f / 25.0f, D_L10_003B2A78);
            CONTROLLER_SetActiveContext__FUi(2);
            state->introShown = 1;
            self->mode = 2;
        }
    }
}
