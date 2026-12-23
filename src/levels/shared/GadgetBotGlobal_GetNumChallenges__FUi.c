/* GadgetBotGlobal_GetNumChallenges__FUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of challenges in the section an id belongs to, 0 when
 * the id is in no section.
 */
typedef struct GadgetBotSectionEntry {
    int unk_00;                 /* 0x00 */
    int unk_04;                 /* 0x04 */
    int unk_08;                 /* 0x08 */
    int numChallenges;          /* 0x0C */
    char pad_10[0x14];
} GadgetBotSectionEntry;

extern GadgetBotSectionEntry D_L01_002B4ED0[];

extern int func_L01_1633F0(unsigned int id);

int GadgetBotGlobal_GetNumChallenges__FUi(unsigned int id)
{
    int section = func_L01_1633F0(id);

    if (section == -1) {
        return 0;
    }
    return D_L01_002B4ED0[section].numChallenges;
}
