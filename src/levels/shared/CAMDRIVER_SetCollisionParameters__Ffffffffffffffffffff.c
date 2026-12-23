/* CAMDRIVER_SetCollisionParameters__Ffffffffffffffffffff -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the camera's collision parameters; one of them has a fixed value while a
 * global setting is on, unless the camera forbids that.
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
    unsigned char unk_40_16 : 5;
    unsigned char unk_21 : 1;               /* bit 21 */
    unsigned char unk_40_22 : 2;
    unsigned char unk_40_24 : 8;
    VEC3 goalUp;                            /* 0x44 */
    char pad_50[0x23C];
    float unk_28C;                          /* 0x28C */
    float unk_290;                          /* 0x290 */
    float unk_294;                          /* 0x294 */
    float unk_298;                          /* 0x298 */
    float unk_29C;                          /* 0x29C */
    float unk_2A0;                          /* 0x2A0 */
    float unk_2A4;                          /* 0x2A4 */
    char pad_2A8[0x8];
    float unk_2B0;                          /* 0x2B0 */
    float unk_2B4;                          /* 0x2B4 */
    float unk_2B8;                          /* 0x2B8 */
    float unk_2BC;                          /* 0x2BC */
    float unk_2C0;                          /* 0x2C0 */
    float unk_2C4;                          /* 0x2C4 */
    char pad_2C8[0x74];
    float unk_33C;                          /* 0x33C */
    float unk_340;                          /* 0x340 */
    float unk_344;                          /* 0x344 */
    float unk_348;                          /* 0x348 */
    float unk_34C;                          /* 0x34C */
    float unk_350;                          /* 0x350 */
} CamDriver;

extern CamDriver D_L01_002D5BA0;
typedef struct GlobalVarsRef {
    GlobalVars *vars;                       /* 0x00 */
} GlobalVarsRef;

extern GlobalVarsRef pGV;

static __inline__ unsigned char IsUnk21Set(const CamDriver *driver)
{
    return driver->unk_21;
}

void CAMDRIVER_SetCollisionParameters__Ffffffffffffffffffff(float unk_28C, float unk_290, float unk_294, float unk_298, float unk_29C,
    float unk_2A0, float unk_2A4, float unk_2B0, float unk_2B4, float unk_2B8,
    float unk_2BC, float unk_2C0, float unk_2C4, float unk_33C, float unk_340,
    float unk_344, float unk_348, float unk_34C, float unk_350)
{
    D_L01_002D5BA0.unk_28C = unk_28C;
    D_L01_002D5BA0.unk_290 = unk_290;
    D_L01_002D5BA0.unk_294 = unk_294;
    D_L01_002D5BA0.unk_298 = unk_298;
    D_L01_002D5BA0.unk_29C = unk_29C;
    D_L01_002D5BA0.unk_2A0 = unk_2A0;
    D_L01_002D5BA0.unk_2A4 = unk_2A4;
    D_L01_002D5BA0.unk_2B0 = unk_2B0;
    D_L01_002D5BA0.unk_2B4 = pGV.vars->unk_42 != 0 && !IsUnk21Set(&D_L01_002D5BA0) ? 0.15f
        : unk_2B4;
    D_L01_002D5BA0.unk_2B8 = unk_2B8;
    D_L01_002D5BA0.unk_2BC = unk_2BC;
    D_L01_002D5BA0.unk_2C0 = unk_2C0;
    D_L01_002D5BA0.unk_2C4 = unk_2C4;
    D_L01_002D5BA0.unk_33C = unk_33C;
    D_L01_002D5BA0.unk_340 = unk_340;
    D_L01_002D5BA0.unk_344 = unk_344;
    D_L01_002D5BA0.unk_348 = unk_348;
    D_L01_002D5BA0.unk_34C = unk_34C;
    D_L01_002D5BA0.unk_350 = unk_350;
}
