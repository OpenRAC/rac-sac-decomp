/* GadgetBotGlobal_IsSectionLocked__FUiUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GadgetBotGlobal_GetSectionPlayedCount__FUiUi.c.
 *
 * Looks up the gadget bot section entry for the given value and returns
 * non-zero when its global flag bit is clear.
 */

typedef struct GadgetBotSectionEntry {
    char pad_00[8];
    unsigned int flag_08;           /* 0x08 */
    char pad_0C[0x18];
} GadgetBotSectionEntry;

extern GadgetBotSectionEntry D_L01_002B4ED0[];
extern int func_L01_1633F0(unsigned int value);
extern int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char mask);

int GadgetBotGlobal_IsSectionLocked__FUiUi(unsigned int base, unsigned int value)
{
    int index;

    index = func_L01_1633F0(value);
    return GLOBAL_GetFlagBit__FUiUc(D_L01_002B4ED0[index].flag_08, (unsigned char)base) == 0;
}
