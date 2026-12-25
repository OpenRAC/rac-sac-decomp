/* GadgetBotController_Init__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the pending reset request, sets up the challenge data and, on level 4
 * outside of a running challenge, makes the camera follow the controller.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
} Moby;

typedef struct MATRIX4 MATRIX4;

typedef struct LevelId {
    int value;                      /* 0x00 */
} LevelId;

extern unsigned char D_L04_00289C98;
extern unsigned char D_L04_00289C99;
extern unsigned char D_L04_00289C9A;
extern int D_L04_00289C9C;
extern unsigned char D_L04_00289C8C;
extern unsigned char g_moby_firstInit;
extern LevelId G_levelId;

extern void GadgetBotGlobal_Init__Fv(void);
extern int Lvl02Controller_GetActiveSegment__Fv(void);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, MATRIX4 *(*fn)(float *, float *, int, void *), void *arg);

int GadgetBotController_Init__FP4Moby(Moby *moby)
{
    D_L04_00289C98 = 0;
    D_L04_00289C99 = 0;
    D_L04_00289C9A = 0;
    GadgetBotGlobal_Init__Fv();
    moby->phase = g_moby_firstInit;
    if ((D_L04_00289C9C == 0 || D_L04_00289C8C) && G_levelId.value == 4 && Lvl02Controller_GetActiveSegment__Fv() == 0)
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, moby);
    return 1;
}
