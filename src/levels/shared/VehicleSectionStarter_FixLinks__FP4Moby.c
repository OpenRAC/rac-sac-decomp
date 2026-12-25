/* VehicleSectionStarter_FixLinks__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the section starter and, on the first start or a restart, starts or
 * quits the vehicle challenge and sets the first section and formation as continue points.
 * The result of resolving the formation link is not used.
 */

typedef struct MobyLink {
    struct Moby *moby;          /* 0x00 */
} MobyLink;

typedef struct StarterParams {
    MobyLink section;           /* 0x00 */
    MobyLink formation;         /* 0x04 */
    unsigned char drawAhead;    /* 0x08 */
} StarterParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    struct StarterParams *params;          /* 0x54 */
} Moby;

extern unsigned char g_moby_firstInit;
extern unsigned char D_L08_001F0814;    /* the starter must run again */
extern unsigned int G_levelId;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);
extern void VehicleChallengeController_StartChallenge__FUiUi(unsigned int challenge, unsigned int level);
extern void VehicleChallengeController_Quit__Fv(void);
extern void VehicleSection_SetDrawAhead__FUc(unsigned char count);
extern void VehicleSection_SetContinuePoint__FP4Moby(Moby *section);
extern void VehicleFormation_SetContinueFormation__FP4Moby(Moby *formation);

void VehicleSectionStarter_FixLinks__FP4Moby(Moby *moby)
{
    StarterParams *params = moby->params;

    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->section, 0) == 0) {
        return;
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->formation, 0);
    if (g_moby_firstInit || D_L08_001F0814) {
        D_L08_001F0814 = 0;
        if (VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(0, G_levelId) == 0) {
            VehicleChallengeController_StartChallenge__FUiUi(0, G_levelId);
        } else if (g_moby_firstInit) {
            VehicleChallengeController_Quit__Fv();
        }
        VehicleSection_SetDrawAhead__FUc(params->drawAhead);
        VehicleSection_SetContinuePoint__FP4Moby(params->section.moby);
        VehicleFormation_SetContinueFormation__FP4Moby(params->formation.moby);
    }
}
