/* CAMDRIVER_SetStrafing__Fb -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the camera whether the player strafes; a global setting can force it on
 * unless the camera forbids that.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;                  /* 0x42 */
} GlobalVars;

typedef struct CamDriver {
    char pad_00[0x40] __attribute__((aligned(8)));
    unsigned char unk_40_0 : 8;
    unsigned char unk_40_8 : 8;
    unsigned char unk_40_16 : 2;
    unsigned char strafing : 1;             /* bit 18 */
    unsigned char unk_40_19 : 2;
    unsigned char unk_21 : 1;               /* bit 21 */
    unsigned char unk_40_22 : 2;
    unsigned char unk_40_24 : 8;
    VEC3 goalUp;                            /* 0x44 */
} CamDriver;

extern CamDriver D_L01_002D5BA0;
extern GlobalVars *pGV;

static __inline__ unsigned char IsForceStrafeOff(const CamDriver *driver)
{
    return driver->unk_21;
}

void CAMDRIVER_SetStrafing__Fb(int strafing)
{
    D_L01_002D5BA0.strafing = strafing || (pGV->unk_42 != 0 && !IsForceStrafeOff(&D_L01_002D5BA0));
}
