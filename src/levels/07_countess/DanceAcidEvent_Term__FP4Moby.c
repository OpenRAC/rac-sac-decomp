/* DanceAcidEvent_Term__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the camera back to its driver when the acid event ends and stops the two
 * sounds of the event that are still playing.
 *
 * Adapted from rac-sac-decomp src/levels/07_countess/DanceFireEvent_Term__FP4Moby.c.
 */

typedef struct AcidEventState {
    char pad_00[0x8];
    unsigned int sounds[2];         /* 0x08 */
} AcidEventState;

typedef struct Moby {
    char pad_00[0x58];
    AcidEventState *state;          /* 0x58 */
} Moby;

extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

void DanceAcidEvent_Term__FP4Moby(Moby *self)
{
    AcidEventState *state = self->state;

    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
        (void *)CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    if (SOUND_IsHandleValid__FUi(state->sounds[0])) {
        SOUND_StopPositionalSound__FUib(state->sounds[0], 0);
    }
    if (SOUND_IsHandleValid__FUi(state->sounds[1])) {
        SOUND_StopPositionalSound__FUib(state->sounds[1], 0);
    }
}
