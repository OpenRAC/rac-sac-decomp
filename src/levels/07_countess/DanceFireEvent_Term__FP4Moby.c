/* DanceFireEvent_Term__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the camera update callback for the dance fire event and stops its
 * positional sound when the sound handle is still valid.
 */

struct DanceFireEventData {
    char pad_00[4];
    unsigned int sound_handle;      /* 0x04 */
};

struct DanceFireEventMoby {
    char pad_00[0x58];
    struct DanceFireEventData *field_58;    /* 0x58 */
};

extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

void DanceFireEvent_Term__FP4Moby(struct DanceFireEventMoby *object)
{
    struct DanceFireEventData *data;

    data = object->field_58;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, (void *)CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    if (SOUND_IsHandleValid__FUi(data->sound_handle) != 0) {
        SOUND_StopPositionalSound__FUib(data->sound_handle, 0);
    }
}
