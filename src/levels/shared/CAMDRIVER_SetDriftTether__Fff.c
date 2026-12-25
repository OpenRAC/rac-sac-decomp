/* CAMDRIVER_SetDriftTether__Fff -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the two limits of the camera driver's drift tether.
 */

typedef struct CamDriver {
    char pad_000[0x164];
    float tetherNear;   /* 0x164 */
    float tetherFar;    /* 0x168 */
} CamDriver;

extern CamDriver D_L01_002D5BA0;

void CAMDRIVER_SetDriftTether__Fff(float near, float far)
{
    D_L01_002D5BA0.tetherNear = near;
    D_L01_002D5BA0.tetherFar = far;
}
