/* VehicleChallengeController_ChallengeFinished__FUiUi -- 388 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends a vehicle challenge: a ring challenge without enough rings asks for a retry,
 * any other end awards the skill points of the level and records the result.
 */

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char unk_0C;                   /* 0x0C */
    unsigned char unk_0D;                   /* 0x0D */
    unsigned char unk_0E;                   /* 0x0E */
} SkillPointTempData;

extern unsigned int g_vcc_ringCount;
extern unsigned int D_L08_001F06C0;
extern unsigned char D_L08_001F06A4;
extern unsigned char D_L08_001F06A5;
extern unsigned int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern void VehicleSectionStarter_Reset__Fv(void);
extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(unsigned int mode, unsigned char a, unsigned char b);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void VehicleChallengeGlobal_SetChallengeWon__FUiUi(unsigned int challenge, unsigned int result);

/* A skill point whose counter has started, but has not reached its end, is won. */
static __inline__ void AwardSkillPoint(unsigned char *counter, unsigned int index, int bit)
{
    if (*counter > 0 && *counter < 0x40) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(index, 0xFF, bit);
        *counter = 0x40;
    }
}

void VehicleChallengeController_ChallengeFinished__FUiUi(unsigned int challenge, unsigned int result)
{
    if (challenge == 2 && g_vcc_ringCount < D_L08_001F06C0) {
        D_L08_001F06A5 = 1;
        VehicleSectionStarter_Reset__Fv();
        PAUSEMODE_SetPauseMode__FUibT1(0x26, 0, 0);
        return;
    }
    switch (G_levelId) {
    case 8:
        if (challenge == 0)
            GLOBAL_SetFlagBit__FUiUcUc(0xAF, 1, 2);
        {
            SkillPointTempData *data = &g_skillPointTempData;

            AwardSkillPoint(&data->unk_0C, 0x19, 6);
        }
        break;
    case 17: {
        SkillPointTempData *data = &g_skillPointTempData;

        AwardSkillPoint(&data->unk_0D, 0x1C, 1);
        AwardSkillPoint(&data->unk_0E, 0x1C, 2);
        break;
    }
    case 28:
        break;
    }
    VehicleChallengeGlobal_SetChallengeWon__FUiUi(challenge, result);
    D_L08_001F06A4 = 1;
    VehicleSectionStarter_Reset__Fv();
}
