/* OperaSeaGodVerse_CanEnd__Fv -- 132 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells whether the sea god verse is in its mode 2 with no enemy left alive.
 * If the skill point value is then set but below its final value, a one-line
 * message is shown, a global flag is set and the value becomes final.
 */

#define SKILL_POINT_DONE 0x40

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0xD];
    unsigned char unk_0D;           /* 0x0D */
} SkillPointTempData;

extern Moby *D_L18_002144F0;
extern SkillPointTempData g_skillPointTempData;

extern int OperaController_AnyEnemiesAlive__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

int OperaSeaGodVerse_CanEnd__Fv(void)
{
    if (D_L18_002144F0->mode == 2 && !OperaController_AnyEnemiesAlive__Fv()) {
        if (g_skillPointTempData.unk_0D != 0 && g_skillPointTempData.unk_0D < SKILL_POINT_DONE) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1C, 0xFF, 5);
            g_skillPointTempData.unk_0D = SKILL_POINT_DONE;
        }
        return 1;
    }
    return 0;
}
