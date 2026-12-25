/* CAMDRIVER_SetCollisionCompressLengths__Fff -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the two lengths of the collision compression of the camera driver.
 */

typedef struct CameraDriver {
    char pad_000[0x2B4];
    float field_2B4;    /* 0x2B4 */
    float field_2B8;    /* 0x2B8 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;

void CAMDRIVER_SetCollisionCompressLengths__Fff(float a, float b)
{
    D_L01_002D5BA0.field_2B4 = a;
    D_L01_002D5BA0.field_2B8 = b;
}
