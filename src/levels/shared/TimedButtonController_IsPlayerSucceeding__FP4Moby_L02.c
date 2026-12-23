/* TimedButtonController_IsPlayerSucceeding__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells how the player is doing on the timed button: 2 when no countdown
 * runs, 0 when it was lost or most of the time is gone, 1 otherwise.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
} Moby;

extern int D_L02_00348E5C; /* length of the countdown, in ticks */
extern int D_L02_0021237C;
extern int D_L02_00348E58; /* ticks elapsed */

int TimedButtonController_IsPlayerSucceeding__FP4Moby(Moby *self)
{
    if (self->mode == 0 || self->mode == 6 || D_L02_00348E5C <= 0) {
        return 2;
    }
    if (D_L02_0021237C != 0 || (float)D_L02_00348E58 / (float)D_L02_00348E5C > 0.75f) {
        return 0;
    }
    return 1;
}
