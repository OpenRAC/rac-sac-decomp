/* Lvl05CardGameController_SwitchToTableCam__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the main camera to the table camera of the card game and flags the player's object.
 */

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;

typedef struct CardGameParams {
    char pad_00[8];
    void *tableCam;         /* 0x08 */
} CardGameParams;

struct Moby {
    char pad_00[0x54];
    CardGameParams *params; /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;     /* 0x64 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;             /* 0x260 */
} PLAYER;

extern Moby *D_L15_0025A1F4;
extern PLAYER *g_pActivePlayer;

extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *data);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id,
    MATRIX4 *(*callback)(float *, float *, int, void *), void *data);

void Lvl05CardGameController_SwitchToTableCam__Fv(void)
{
    PLAYER *player = g_pActivePlayer;

    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, D_L15_0025A1F4->params->tableCam);
    player->moby->flags |= 0x20;
}
