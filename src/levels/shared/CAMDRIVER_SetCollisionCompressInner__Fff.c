/* CAMDRIVER_SetCollisionCompressInner__Fff -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the two inner values of the collision compression of the camera driver.
 */

typedef struct CameraDriver {
    char pad_000[0x2C0];
    float field_2C0;    /* 0x2C0 */
    float field_2C4;    /* 0x2C4 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;

void CAMDRIVER_SetCollisionCompressInner__Fff(float a, float b)
{
    D_L01_002D5BA0.field_2C0 = a;
    D_L01_002D5BA0.field_2C4 = b;
}
