/* GadgetBotChallenge_EndChallenge__FP4Moby -- 492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends a gadget bot challenge and awards the skill points for a fast enough
 * time or a challenge completed without losses.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
    char pad_58[0x18];
    float time;                     /* 0x70 */
    char pad_74[7];
    unsigned char challengeId;      /* 0x7B */
} Moby;

typedef struct ControllerParams {
    char pad_00[8];
    signed char challengeIds[5];    /* 0x08 */
} ControllerParams;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char progress;         /* 0x0C */
} SkillPointTempData;

#define SKILL_POINT_DONE 0x40

extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;

extern void GadgetBotController_NotifyActiveChallengeCompleted__Fv(void);
extern Moby *GadgetBotController_GetInstance__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ int FindChallenge(const ControllerParams *params, int id)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (id == params->challengeIds[i])
            return i;
    }
    return -1;
}

void GadgetBotChallenge_EndChallenge__FP4Moby(Moby *self)
{
    GadgetBotController_NotifyActiveChallengeCompleted__Fv();

    if (G_levelId == 28) {
        if (g_skillPointTempData.progress > 0 && g_skillPointTempData.progress < SKILL_POINT_DONE
            && self->time <= 270.0f) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1F, 0xFF, 3);
            g_skillPointTempData.progress = SKILL_POINT_DONE;
        }
    }
    if (G_levelId == 20) {
        if (g_skillPointTempData.progress > 0 && g_skillPointTempData.progress < SKILL_POINT_DONE
            && self->time <= 505.0f) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1D, 0xFF, 1);
            g_skillPointTempData.progress = SKILL_POINT_DONE;
        }
    }
    if (G_levelId == 4) {
        int id = self->challengeId;

        if (FindChallenge(GadgetBotController_GetInstance__Fv()->params, id) == 0) {
            if (!GLOBAL_GetFlagBit__FUiUc(0x18, 6) && self->time <= 85.0f) {
                GLOBAL_SetFlagBit__FUiUcUc(0x18, 0xFF, 6);
                HUD_oneLiner__FPCcUi(0, 0x765);
            }
            if (g_skillPointTempData.progress > 0 && g_skillPointTempData.progress < SKILL_POINT_DONE) {
                HUD_oneLiner__FPCcUi(0, 0x765);
                GLOBAL_SetFlagBit__FUiUcUc(0x18, 0xFF, 7);
                g_skillPointTempData.progress = SKILL_POINT_DONE;
            }
        }
    }
}
