/* CAMDRIVER_EnableControl__Fb -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the control of the camera driver on or off.
 */

typedef struct CameraDriver {
    char pad_00[0x40];
    unsigned long long field_40_0 : 10;
    unsigned long long controlEnabled : 1;    /* 0x40, bit 10 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;

void CAMDRIVER_EnableControl__Fb(unsigned char enable)
{
    D_L01_002D5BA0.controlEnabled = enable;
}
