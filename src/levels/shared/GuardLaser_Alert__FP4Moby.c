/* GuardLaser_Alert__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the alarm of a guard laser: activates the sentry turrets linked to it,
 * breaks Clank's stealth and turns off the laser and its partner.
 */

typedef struct GuardLaserParams {
    char pad_00[8];
    struct Moby *turrets[2];                /* 0x08 */
    char pad_10[0x10];
    struct Moby *partner;                   /* 0x20 */
} GuardLaserParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    GuardLaserParams *params;               /* 0x54 */
} Moby;

extern void SentryTurret02_Activate__FP4Moby(Moby *moby);
extern void CLANKSTEALTH_BreakStealth__Fv(void);
extern void GuardLaser_TurnOff__FP4Moby(Moby *moby);

void GuardLaser_Alert__FP4Moby(Moby *moby)
{
    GuardLaserParams *params = moby->params;

    if (moby->mode != 1) {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            if (params->turrets[i] != 0) {
                SentryTurret02_Activate__FP4Moby(params->turrets[i]);
            }
        }
        CLANKSTEALTH_BreakStealth__Fv();
        GuardLaser_TurnOff__FP4Moby(moby);
        if (params->partner != 0) {
            GuardLaser_TurnOff__FP4Moby(params->partner);
        }
    }
}
