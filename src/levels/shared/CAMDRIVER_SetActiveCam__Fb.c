/* CAMDRIVER_SetActiveCam__Fb -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets or clears the active camera flag of the camera driver.
 */

typedef struct CameraDriver {
    char pad_00[0x40];
    unsigned long long field_40_0 : 3;
    unsigned long long activeCam : 1;    /* 0x40, bit 3 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;

void CAMDRIVER_SetActiveCam__Fb(unsigned char active)
{
    D_L01_002D5BA0.activeCam = active;
}
