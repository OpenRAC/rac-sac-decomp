/* Lvl05CardGameController_SwitchToCircleCam__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a flag of the player's moby and switches to the camera that
 * circles the card table.
 */

typedef struct MATRIX4 MATRIX4;

typedef struct CardGameParams {
    char pad_00[0x38];
    MATRIX4 *circleCamera;          /* 0x38 */
} CardGameParams;

typedef struct Moby {
    char pad_00[0x54];
    CardGameParams *params;         /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern Moby *D_L15_0025A1F4;

extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);

void Lvl05CardGameController_SwitchToCircleCam__Fv(void)
{
    CardGameParams *params = D_L15_0025A1F4->params;

    g_pActivePlayer->moby->flags &= ~0x20;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, (void *)CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->circleCamera);
}
