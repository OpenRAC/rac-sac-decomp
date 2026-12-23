/* CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the camera a second point to keep in view, with its two parameters, and
 * optionally restarts the blend towards it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CamDriver {
    char pad_00[0x40];
    unsigned long long unk_0 : 5;           /* 0x40 */
    unsigned long long secondaryReady : 1;  /* bit 5 */
    unsigned long long unk_6 : 11;
    unsigned long long hasSecondary : 1;    /* bit 17 */
    unsigned long long unk_18 : 46;
    char pad_48[0x20C];
    VEC3 secondaryTarget;                   /* 0x254 */
    float unk_260;                          /* 0x260 */
    float unk_264;                          /* 0x264 */
} CamDriver;

extern CamDriver D_L01_002D5BA0;

void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float a, float b,
    int restart)
{
    D_L01_002D5BA0.hasSecondary = 1;
    D_L01_002D5BA0.secondaryTarget = *target;
    D_L01_002D5BA0.unk_260 = a;
    D_L01_002D5BA0.unk_264 = b;
    if (restart)
        D_L01_002D5BA0.secondaryReady = 0;
}
