/* DanceLightEvent_Term__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the camera back to its driver when the light event ends and stops the
 * sound of the event if it is still playing.
 *
 * Adapted from rac-sac-decomp src/levels/07_countess/DanceFireEvent_Term__FP4Moby.c.
 */

typedef struct LightEventState {
    char pad_00[0x24];
    unsigned int sound;             /* 0x24 */
} LightEventState;

typedef struct Moby {
    char pad_00[0x58];
    LightEventState *state;         /* 0x58 */
} Moby;

extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

void DanceLightEvent_Term__FP4Moby(Moby *self)
{
    LightEventState *state = self->state;

    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
        (void *)CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
    }
}
