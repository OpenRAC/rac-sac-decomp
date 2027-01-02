/* SkyscrapersHelpManager_Update__FP4Mobyf -- 568 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reacts to the ninja waves being spawned, shows the cufflink bomb and camera
 * help texts, and awards the two skill points tied to trigger volumes.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x54 - 0x46];
    struct HelpParams *params;      /* 0x54 */
    struct HelpState *state;        /* 0x58 */
} Moby;

typedef struct HelpParams {
    Moby *wave1;                    /* 0x00 */
    Moby *wave2;                    /* 0x04 */
    void *cameraTrigger;            /* 0x08 */
    void *skillTrigger1;            /* 0x0C */
    void *skillTrigger2;            /* 0x10 */
    void *bombTrigger;              /* 0x14 */
} HelpParams;

typedef struct HelpState {
    unsigned int lastInputFrame;    /* 0x00 */
} HelpState;

extern char D_L04_002C9EE0[];
extern char D_L04_002C9F00[];
extern unsigned char D_L04_0028AEAC;
extern unsigned int D_L04_0028AEA8;
extern unsigned int g_frameCount;
extern unsigned char g_skillPointTempData[];

extern void SkyscrapersHelpManager_NinjaWave1Spawned__FP4Moby(Moby *self);
extern void SkyscrapersHelpManager_NinjaWave2Spawned__FP4Moby(Moby *self);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_PretendHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const void *trigger);
extern int CAMDRIVER_GetFramesSinceInput__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

#define SHOW_HELP(text, id) \
    do { HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); } while (0)

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

void SkyscrapersHelpManager_Update__FP4Mobyf(Moby *self, float dt)
{
    HelpParams *params = self->params;
    HelpState *state = self->state;

    if (params->wave1 != 0 && IsInMode(params->wave1, 3)) {
        SkyscrapersHelpManager_NinjaWave1Spawned__FP4Moby(self);
        params->wave1 = 0;
    }
    if (params->wave2 != 0 && IsInMode(params->wave2, 3)) {
        SkyscrapersHelpManager_NinjaWave2Spawned__FP4Moby(self);
        params->wave2 = 0;
    }

    if (!HUDHELP_WasShown__Fi(-0x47)) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->bombTrigger))
            SHOW_HELP(D_L04_002C9EE0, -0x47);
    }

    if (D_L04_0028AEAC) {
        int idleFrames = CAMDRIVER_GetFramesSinceInput__Fv();
        unsigned int elapsed = g_frameCount - state->lastInputFrame;

        if (idleFrames == 1) {
            if ((float)elapsed >= 1.5f * 25.0f)
                D_L04_0028AEA8++;
            state->lastInputFrame = g_frameCount;
        }
    }

    if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->cameraTrigger)) {
        if (D_L04_0028AEA8 < 10)
            SHOW_HELP(D_L04_002C9F00, -0xC0);
        HUDHELP_PretendHelpWasShown__Fi(-0xC0);
        D_L04_0028AEAC = 0;
    }

    if (g_skillPointTempData[0xE] > 0 && g_skillPointTempData[0xE] < 0x40) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->skillTrigger1)) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x19, 0xFF, 1);
            g_skillPointTempData[0xE] = 0x40;
        }
    }
    if (g_skillPointTempData[0xF] > 0 && g_skillPointTempData[0xF] < 0x40) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->skillTrigger2)) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x19, 0xFF, 2);
            g_skillPointTempData[0xF] = 0x40;
        }
    }
}
