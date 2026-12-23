/* CAMDRIVER_SetCollision__FbN20 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the camera driver's three collision options on or off.
 */

typedef struct CamDriver {
    char pad_00[0x40];
    unsigned long long collide : 1;     /* 0x40, bit 0 */
    unsigned long long collide_1 : 1;   /* bit 1 */
    unsigned long long collide_2 : 1;   /* bit 2 */
    unsigned long long unk_3 : 61;
} CamDriver;

extern CamDriver D_L01_002D5BA0;

void CAMDRIVER_SetCollision__FbN20(unsigned char collide, unsigned char collide_1,
    unsigned char collide_2)
{
    D_L01_002D5BA0.collide = collide;
    D_L01_002D5BA0.collide_1 = collide_1;
    D_L01_002D5BA0.collide_2 = collide_2;
}
