/* GadgetBotGlobal_SetChallengeWon__FUiUi -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records a won gadgebot challenge and unlocks the next one. The first win of the
 * first challenge also completes the level, except on level 4.
 */

typedef struct GadgetBotSectionEntry {
    int unk_00;                     /* 0x00 */
    unsigned int flagBase;          /* 0x04 */
    unsigned int lockFlag;          /* 0x08 */
    unsigned int numSections;       /* 0x0C */
    unsigned int rewards[5];        /* 0x10 */
} GadgetBotSectionEntry;

extern GadgetBotSectionEntry D_L01_002B4ED0[];
extern int func_L01_1633F0(unsigned int value);
extern unsigned int GadgetBotGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);
extern void GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int can);
extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern void GadgetBotGlobal_SetSectionLocked__FbUiUi(int locked, unsigned int section, unsigned int level);

void GadgetBotGlobal_SetChallengeWon__FUiUi(unsigned int section, unsigned int level)
{
    int index = func_L01_1633F0(level);
    unsigned int flag;

    if (section == 0 && GadgetBotGlobal_GetSectionPlayedCount__FUiUi(0, level) == 0 && level != 4) {
        GLOBALVARS_SetCanGoToLevel__FUib(level + 1, 1);
        LEVEL_OnSuccessfulCompletion__Fv();
    }
    flag = D_L01_002B4ED0[index].flagBase + section;
    GLOBAL_SetFlag__FUiUcUc(flag, GLOBAL_GetFlag__FUiUc(flag, 0xFF) + 1, 0xFF);
    section++;
    if (section < D_L01_002B4ED0[index].numSections)
        GadgetBotGlobal_SetSectionLocked__FbUiUi(0, section, level);
}
