/* VehicleChallengeController_Init__FP4Moby -- 264 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up the vehicle challenge: its time, the number of rings to collect (never more
 * than the level has) and the text that announces it.
 */

typedef struct Moby Moby;

typedef struct ChallengeParams {
    float time;                             /* 0x00 */
    unsigned int ringCount;                 /* 0x04 */
    Moby *target;                           /* 0x08 */
} ChallengeParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x0E];
    ChallengeParams *params;                /* 0x54 */
    char pad_58[0x0C];
    unsigned int flags;                     /* 0x64 */
};

extern float D_L08_001F06AC;
extern unsigned int D_L08_001F06B4;
extern float D_L08_001F06BC;
extern unsigned int D_L08_001F06C0;
extern char D_L08_00322488[];

extern void SCRNCHALLMENU_EnableVehicle__Fv(void);
extern unsigned int CollectionRing_GetTotalRings__Fv(void);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int VehicleChallengeController_Init__FP4Moby(Moby *moby)
{
    ChallengeParams *params;

    SCRNCHALLMENU_EnableVehicle__Fv();
    params = moby->params;
    moby->mode = 0;
    D_L08_001F06BC = params->time;
    D_L08_001F06C0 = MIN(CollectionRing_GetTotalRings__Fv(), params->ringCount);
    D_L08_001F06AC = D_L08_001F06B4;
    sprintf(D_L08_00322488, GetStr__Fi(0xA69), D_L08_001F06C0);
    if (params->target != 0 && (params->target->flags & 1) == 0) {
        params->target = 0;
    }
    return 1;
}
