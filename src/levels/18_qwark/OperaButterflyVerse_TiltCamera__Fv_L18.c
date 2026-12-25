/* OperaButterflyVerse_TiltCamera__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the camera height for the butterfly verse, unless the player has the
 * second bit of its state flags set.
 */

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int flags;             /* 0x264 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);

void OperaButterflyVerse_TiltCamera__Fv(void)
{
    if (!(g_pActivePlayer->flags & 2)) {
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(7.0f, 100, 0.5f, 0);
    }
}
