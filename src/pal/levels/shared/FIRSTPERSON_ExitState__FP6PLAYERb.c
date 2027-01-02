/* FIRSTPERSON_ExitState__FP6PLAYERb -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Leaves the first-person state: clears the player's counters, restores the
 * camera blends and either re-arms the system update or blends back to the
 * default camera.
 */

extern void func_L01_1825A0(char *p, int a);
extern void PLAYER_LookAt__FP6PLAYERPC4VEC3(char *p, char *v);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(char *v, int ms, float f, int blend);
extern void CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend(int a, float f, int blend);
extern void CAMDRIVER_RestoreHeight__Fif16CamPropertyBlend(int a, float f, int blend);
extern void CAMDRIVER_RestoreElevation__Fif16CamPropertyBlend(int a, float f, int blend);
extern void CAMDRIVER_RestoreTargetLookUp__Fif16CamPropertyBlend(int a, float f, int blend);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *m);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int id, void *fn, void *m, void *a, void *b, float f);

static __inline__ int IsNotState(int state, int id)
{
    return state != id;
}

void FIRSTPERSON_ExitState__FP6PLAYERb(char *p, int b)
{
    float one;

    *(int *)(p + 0x6F0) = 0;
    *(int *)(p + 0x748) = 0;
    func_L01_1825A0(p, 1);
    if (IsNotState(*(int *)(p + 0x61C), 1)) {
        PLAYER_LookAt__FP6PLAYERPC4VEC3(p, p + 0x60);
    }
    one = 1.0f;
    CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(p + 0x598, 1000, one, 3);
    CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend(0, one, 2);
    CAMDRIVER_RestoreHeight__Fif16CamPropertyBlend(0, one, 2);
    CAMDRIVER_RestoreElevation__Fif16CamPropertyBlend(0, one, 2);
    CAMDRIVER_RestoreTargetLookUp__Fif16CamPropertyBlend(0, one, 2);
    if (b) {
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, (void *)CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    } else {
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
            0, (void *)CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, p + 0x578, p + 0x620, -(1.0f / (0.6f * 25.0f)));
    }
    *(int *)(p + 0x61C) = 5;
}
