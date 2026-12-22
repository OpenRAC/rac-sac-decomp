/* func_L01_0A68B8 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Colours the list of skill points: white for those already won, grey for the others.
 */

typedef struct tPAUSEMENU tPAUSEMENU;

typedef struct SkillPointInfo {
    int flag;                       /* 0x00 */
    char pad_04[0xC];
} SkillPointInfo;

extern SkillPointInfo SCRNSKILLPOINT_info[];
extern char D_L01_003A9750[];
extern int GLOBAL_GetFlagBit__FUiUc(unsigned int index, unsigned char bit);

extern int PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(
    tPAUSEMENU *menu, unsigned int item, unsigned int subnode, unsigned int color,
    unsigned int selectedColor, unsigned int disabledColor, int blink);

void func_L01_0A68B8(void)
{
    const SkillPointInfo *info = SCRNSKILLPOINT_info;
    unsigned int i;

    for (i = 0; i < 65; i++) {
        int flag = info->flag;
        unsigned int color;

        info++;
        if (GLOBAL_GetFlagBit__FUiUc((flag >> 3) + 24, flag & 7))
            color = 0xFFFFFFFF;
        else
            color = 0xFF808080;
        PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib((tPAUSEMENU *)D_L01_003A9750, i, 0, color,
                                                                 color, 0xFF808080, 0);
    }
}
