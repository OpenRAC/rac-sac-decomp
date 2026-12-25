/* CAMDRIVER_DisableStrafeLockMode__Fv -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the camera driver flag that disables the strafe lock mode.
 */

typedef struct CameraDriver {
    char pad_00[0x40];
    unsigned long long field_40_0 : 21;
    unsigned long long strafeLockDisabled : 1;    /* 0x40, bit 21 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;

void CAMDRIVER_DisableStrafeLockMode__Fv(void)
{
    D_L01_002D5BA0.strafeLockDisabled = 1;
}
