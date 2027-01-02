/* KudzuEye_Begin__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the eye fight once: resets its timers and health, and awards the skill point
 * when the stored progress counter is running.
 */

typedef struct {
    char pad_000[0x19C];
    float healthScale;           /* 0x19C */
    float unk_1A0;               /* 0x1A0 */
    char pad_1A4[0x04];
    unsigned char unk_1A8;       /* 0x1A8 */
} KudzuEyeState;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;          /* 0x45 */
    char pad_46[0x12];
    KudzuEyeState *state;        /* 0x58 */
    char pad_5C[0x14];
    int target;                  /* 0x70 */
    unsigned short drawFlags;    /* 0x74 */
} Moby;

typedef struct {
    char pad_00[0x0C];
    unsigned char count;         /* 0x0C */
} SkillPointTempData;

extern Moby *D_L23_0020C574;
extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

void KudzuEye_Begin__FP4Moby(Moby *self)
{
    KudzuEyeState *state = D_L23_0020C574->state;

    if (D_L23_0020C574->mode == 0) {
        D_L23_0020C574->mode = 1;
        state->unk_1A8 = 0;
        D_L23_0020C574->target = 0;
        state->healthScale = 1.0f;
        ENEMYSTATS_GetHealth__FUiUib(0x611FBB6B, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
        state->unk_1A0 = 0.0f;
        self->drawFlags = 0xFFEA;
        if (g_skillPointTempData.count >= 1 && g_skillPointTempData.count < 0x40) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1D, 0xFF, 7);
            g_skillPointTempData.count = 0x40;
        }
    }
}
