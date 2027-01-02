/* VehicleChallengeController_Update__FP4Mobyf -- 696 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the current vehicle challenge: handles pending resets and restarts,
 * and for the timed challenge drives the timer, the enemy counter and the
 * fade that ends it.
 */

typedef struct Trigger {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Trigger;

typedef struct ControllerParams {
    char pad_00[8];
    Trigger *trigger;               /* 0x08 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    ControllerParams *params;       /* 0x54 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0xD];
    unsigned char fastFinish;       /* 0x0D */
} SkillPointTempData;

extern unsigned char D_L08_001F06A5;
extern float D_L08_001F06AC;
extern unsigned char D_L08_001F06B8;
extern unsigned char D_L08_001F06B9;
extern unsigned char D_L08_001F06BA;
extern unsigned int D_L08_001F06C0;
extern unsigned int g_vcc_ringCount;
extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;

extern void VehicleChallengeController_Reset__Fv(void);
extern void VehicleSectionStarter_Reset__Fv(void);
extern unsigned int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void VehicleChallengeController_StartChallenge__FUiUi(unsigned int challenge, unsigned int level);
extern void VehicleChallengeController_ChallengeFinished__FUiUi(unsigned int challenge, unsigned int level);
extern void VehicleChallengeController_UpdateSkillPoints__Fv(void);
extern void PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(unsigned int screen);
extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(int mode, unsigned char a, int b);
extern void HUDTIMER_Refresh__FUifUc(unsigned int id, float time, unsigned char frames);
extern void HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(unsigned int id, unsigned int current, unsigned int total, unsigned char frames, const char *text);
extern int VehicleFormation_GetCurrentEnemyNumber__Fv(void);
extern int VehicleFormation_GetTotalEnemyCount__Fv(void);
extern int VehicleSectionEnder_IsCheckingOrEnding__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);

void VehicleChallengeController_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerParams *params = self->params;
    unsigned int challenge;

    if (params->trigger != 0) {
        if (params->trigger->flags & 1) {
            return;
        }
        params->trigger = 0;
        VehicleChallengeController_Reset__Fv();
        D_L08_001F06BA = 1;
    }

    if (D_L08_001F06B8) {
        D_L08_001F06B8 = 0;
        VehicleSectionStarter_Reset__Fv();
        PAUSEMODE_SetPauseMode__FUibT1(0x26, 0, 0);
        return;
    }
    if (D_L08_001F06B9) {
        D_L08_001F06B9 = 0;
        VehicleSectionStarter_Reset__Fv();
        VehicleChallengeController_StartChallenge__FUiUi(VehicleChallengeController_GetCurrentChallenge__Fv(), G_levelId);
        return;
    }
    if (D_L08_001F06BA) {
        D_L08_001F06BA = 0;
    }

    PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(0xF);
    VehicleChallengeController_UpdateSkillPoints__Fv();
    challenge = VehicleChallengeController_GetCurrentChallenge__Fv();
    switch (challenge) {
    case 0:
        break;
    case 1:
        D_L08_001F06AC -= 1.0f / 25.0f;
        if (self->mode == 0) {
            HUDTIMER_Refresh__FUifUc(0x1222, D_L08_001F06AC, 0x4B);
            if (D_L08_001F06AC <= 0.0f) {
                D_L08_001F06A5 = 1;
                VehicleSectionStarter_Reset__Fv();
                PAUSEMODE_SetPauseMode__FUibT1(0x26, 0, 0);
            }
            {
                int current = VehicleFormation_GetCurrentEnemyNumber__Fv();
                int total = VehicleFormation_GetTotalEnemyCount__Fv();
                HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(0x1223, current, total, 0x4B, 0);
            }
            if (VehicleSectionEnder_IsCheckingOrEnding__Fv()) {
                if (G_levelId == 0x1A) {
                    if (g_skillPointTempData.fastFinish > 0 && g_skillPointTempData.fastFinish < 0x40) {
                        if (D_L08_001F06AC > 60.0f) {
                            HUD_oneLiner__FPCcUi(0, 0x765);
                            GLOBAL_SetFlagBit__FUiUcUc(0x1E, 0xFF, 6);
                            g_skillPointTempData.fastFinish = 0x40;
                        } else {
                            g_skillPointTempData.fastFinish = 0x80;
                        }
                    }
                }
                self->mode = 1;
                D_L08_001F06AC = 3.0f;
            }
        } else if (self->mode == 1) {
            if (D_L08_001F06AC <= 0.0f) {
                self->mode = 2;
            }
        } else {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                VehicleChallengeController_ChallengeFinished__FUiUi(1, G_levelId);
                PAUSEMODE_SetPauseMode__FUibT1(0x26, 0, 0);
            }
        }
        break;
    case 2:
        HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(0x43B, g_vcc_ringCount, D_L08_001F06C0, 0x4B, 0);
        break;
    }
}
