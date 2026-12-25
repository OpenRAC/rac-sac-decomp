/* CAMDRIVER_SetTargetJoyInputs__Fff -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the two target stick inputs of the camera driver.
 */

typedef struct CamDriver {
    char pad_000[0x20C];
    float targetJoyX;   /* 0x20C */
    char pad_210[0x218 - 0x210];
    float targetJoyY;   /* 0x218 */
} CamDriver;

extern CamDriver D_L01_002D5BA0;

void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y)
{
    D_L01_002D5BA0.targetJoyX = x;
    D_L01_002D5BA0.targetJoyY = y;
}
