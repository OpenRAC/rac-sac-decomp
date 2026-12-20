/* GadgetBotGlobal_GetSectionPlayedCount__FUiUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the global flag for a gadget bot section entry, offset by the
 * given base, and returns its value.
 */

typedef struct GadgetBotSectionEntry {
    int pad_00;
    int flag_base;       /* 0x04 */
    char pad_08[0x1C];
} GadgetBotSectionEntry;

extern GadgetBotSectionEntry D_L01_002B4ED0[];
extern int func_L01_1633F0(unsigned int value);
extern int GLOBAL_GetFlag__FUiUc(unsigned int flag, unsigned char mask);

int GadgetBotGlobal_GetSectionPlayedCount__FUiUi(unsigned int base, unsigned int value)
{
    int index;

    index = func_L01_1633F0(value);
    return GLOBAL_GetFlag__FUiUc(D_L01_002B4ED0[index].flag_base + base, 0xFF);
}
