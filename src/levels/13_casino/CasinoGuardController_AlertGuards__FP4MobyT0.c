/* CasinoGuardController_AlertGuards__FP4MobyT0 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends all guards of a controller after Clank and fails the casino mission on
 * account of the given moby.
 */

struct Moby;

typedef struct GuardControllerParams {
    struct Moby *guards[14];        /* 0x00, as many as the mode says */
} GuardControllerParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    GuardControllerParams *params;  /* 0x54 */
} Moby;

extern void CasinoGuard_GoKillClank__FP4Moby(Moby *guard);
extern void Level05CasinoController_MissionFailed__FP4Mobyb(Moby *moby, int shout);

void CasinoGuardController_AlertGuards__FP4MobyT0(Moby *self, Moby *moby)
{
    GuardControllerParams *params = self->params;
    int i;

    for (i = 0; i < self->mode; i++)
        CasinoGuard_GoKillClank__FP4Moby(params->guards[i]);
    Level05CasinoController_MissionFailed__FP4Mobyb(moby, 1);
}
