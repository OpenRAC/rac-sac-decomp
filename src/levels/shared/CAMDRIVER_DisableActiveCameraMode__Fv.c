/* CAMDRIVER_DisableActiveCameraMode__Fv -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the camera driver flag that disables the active camera mode.
 */

typedef struct CameraDriver {
    char pad_00[0x40];
    unsigned long long field_40_0 : 20;
    unsigned long long activeCameraDisabled : 1;    /* 0x40, bit 20 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;

void CAMDRIVER_DisableActiveCameraMode__Fv(void)
{
    D_L01_002D5BA0.activeCameraDisabled = 1;
}
