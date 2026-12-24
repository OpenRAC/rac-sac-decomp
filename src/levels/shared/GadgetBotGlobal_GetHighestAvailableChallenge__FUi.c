/* GadgetBotGlobal_GetHighestAvailableChallenge__FUi -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the number of the last unlocked gadgebot challenge of a level, or -1.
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
extern int GadgetBotGlobal_IsSectionLocked__FUiUi(unsigned int section, unsigned int level);

int GadgetBotGlobal_GetHighestAvailableChallenge__FUi(unsigned int level)
{
    int index = func_L01_1633F0(level);
    unsigned int section;

    if (index == -1)
        return -1;
    section = 0;
    while (section < D_L01_002B4ED0[index].numSections
           && !GadgetBotGlobal_IsSectionLocked__FUiUi(section, level))
        section++;
    return section - 1;
}
