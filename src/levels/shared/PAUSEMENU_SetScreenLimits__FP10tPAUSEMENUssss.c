/* PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the screen rectangle of a pause menu and derives from it the vertical
 * span of a whole number of items and a strip 16 units wide along the right
 * edge. The retail code asks for the item height twice, once to divide and once
 * to multiply.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B9E90.c.
 */

typedef struct tPAUSEMENU {
    char pad_00[0x50];
    int limitTop;           /* 0x50 */
    int limitBottom;        /* 0x54 */
    int limitLeft;          /* 0x58 */
    int limitRight;         /* 0x5C */
    char pad_60[0x20];
    int unk_80;             /* 0x80 */
    int unk_84;             /* 0x84 */
    int stripTop;           /* 0x88 */
    int stripBottom;        /* 0x8C */
    int stripLeft;          /* 0x90 */
    int stripRight;         /* 0x94 */
    int unk_98;             /* 0x98 */
    unsigned char unk_9C;   /* 0x9C */
    char pad_9D[3];
    int unk_A0;             /* 0xA0 */
} tPAUSEMENU;

extern int PAUSEMENU_IndividualItemHeight__FP10tPAUSEMENU(tPAUSEMENU *menu);

int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *menu, short left, short top, short right, short bottom)
{
    int height;
    int itemHeight;

    menu->limitBottom = bottom;
    menu->limitTop = top;
    menu->limitRight = right;
    menu->unk_80 = top;
    menu->limitLeft = left;
    height = PAUSEMENU_IndividualItemHeight__FP10tPAUSEMENU(menu);
    itemHeight = PAUSEMENU_IndividualItemHeight__FP10tPAUSEMENU(menu);
    menu->unk_84 = (bottom - top) / height * itemHeight + top;
    menu->stripBottom = bottom;
    menu->stripTop = top;
    menu->stripRight = right;
    menu->stripLeft = right - 0x10;
    menu->unk_98 = 2;
    menu->unk_9C = 0;
    menu->unk_A0 = 3;
    return 1;
}
