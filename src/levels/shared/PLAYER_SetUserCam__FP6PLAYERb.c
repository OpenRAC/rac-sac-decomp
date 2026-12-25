/* PLAYER_SetUserCam__FP6PLAYERb -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the camera of the player as controlled by the user and, when asked, switches
 * the camera driver off.
 */

typedef struct {
    char pad_000[0x264];
    unsigned int flags; /* 0x264 */
} PLAYER;

extern void CAMDRIVER_SetActiveCam__Fb(int on);

void PLAYER_SetUserCam__FP6PLAYERb(PLAYER *self, int stopDriver)
{
    self->flags |= 0x10;
    if (stopDriver) {
        CAMDRIVER_SetActiveCam__Fb(0);
    }
}
