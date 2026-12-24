/* GadgetBotGlobal_AreAllChallengesCompleted__FUi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether every gadgebot challenge of a level has been won at least once.
 */

typedef struct GadgetBotSectionEntry {
    int unk_00;                     /* 0x00 */
    unsigned int flagBase;          /* 0x04 */
    unsigned int lockFlag;          /* 0x08 */
    unsigned int numSections;       /* 0x0C */
    unsigned int rewards[5];        /* 0x10 */
} GadgetBotSectionEntry;

extern const GadgetBotSectionEntry D_L01_002B4ED0[];
extern int func_L01_1633F0(unsigned int value);
extern unsigned int GadgetBotGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);

int GadgetBotGlobal_AreAllChallengesCompleted__FUi(unsigned int level)
{
    int index = func_L01_1633F0(level);
    unsigned int i;

    if (index == -1)
        return 0;
    for (i = 0; i < D_L01_002B4ED0[index].numSections; i++) {
        if (GadgetBotGlobal_GetSectionPlayedCount__FUiUi(i, level) == 0)
            return 0;
    }
    return 1;
}
