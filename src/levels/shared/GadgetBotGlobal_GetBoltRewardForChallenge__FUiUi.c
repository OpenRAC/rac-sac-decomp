/* GadgetBotGlobal_GetBoltRewardForChallenge__FUiUi -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the bolts earned by winning a gadgebot challenge: the full reward the
 * first time, a quarter of it afterwards, -1 when there is no such challenge.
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
extern int G_levelId;
extern unsigned int GadgetBotGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);

int GadgetBotGlobal_GetBoltRewardForChallenge__FUiUi(unsigned int section, unsigned int level)
{
    int index = func_L01_1633F0(level);
    float scale;

    if (index == -1)
        return -1;
    if (section >= 5)
        return -1;
    scale = 1.0f;
    if (GadgetBotGlobal_GetSectionPlayedCount__FUiUi(section, G_levelId) != 0)
        scale = 0.25f;
    return (int)(D_L01_002B4ED0[index].rewards[section] * scale);
}
