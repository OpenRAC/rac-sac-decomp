/* Arena4_OnlyEnvironmentKillsCount__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the arena to counting only kills made by the environment, marks the
 * three hazards for it, and tells whether the challenge has been failed.
 */

typedef struct HazardParams {
    int mode;                               /* 0x00 */
} HazardParams;

typedef struct Hazard {
    char pad_00[0x54];
    HazardParams *params;                   /* 0x54 */
} Hazard;

typedef struct ControllerParams {
    char pad_00[0x6C];
    Hazard *hazards[3];                     /* 0x6C */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;               /* 0x54 */
} Moby;

extern unsigned char D_L21_0028D188;
extern unsigned char D_L21_0028D19C;
extern unsigned int D_L21_0028D1A0;

extern unsigned int Arena_GetEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv(void);

unsigned char Arena4_OnlyEnvironmentKillsCount__FP4Moby(Moby *moby)
{
    ControllerParams *params;
    unsigned int i;

    D_L21_0028D188 = 1;
    if (Arena_GetEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv() > D_L21_0028D1A0) {
        D_L21_0028D19C = 1;
    }
    params = moby->params;
    for (i = 0; i < 3; i++) {
        params->hazards[i]->params->mode = 2;
    }
    return D_L21_0028D19C;
}
