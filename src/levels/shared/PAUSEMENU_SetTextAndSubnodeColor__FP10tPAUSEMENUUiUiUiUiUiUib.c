/* PAUSEMENU_SetTextAndSubnodeColor__FP10tPAUSEMENUUiUiUiUiUiUib -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the text of one column of a menu item together with the three colours of its own,
 * and makes the column use them. Returns 0 when the text could not be set.
 */

typedef struct PauseMenuNode {
    char pad_00[0x18];
    unsigned int color;             /* 0x18 */
    unsigned int selectedColor;     /* 0x1C */
    unsigned int disabledColor;     /* 0x20 */
    char pad_24[0xC];
} PauseMenuNode;

typedef struct tPAUSEMENU {
    PauseMenuNode **items;          /* 0x00 */
} tPAUSEMENU;

extern int PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(tPAUSEMENU *menu, unsigned int row, unsigned int column, unsigned int text, int center);
extern int PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(tPAUSEMENU *menu, unsigned int row, unsigned int column, int use);

static __inline__ PauseMenuNode *GetNode(tPAUSEMENU *menu, unsigned int row, unsigned int column)
{
    return &menu->items[row][column];
}

int PAUSEMENU_SetTextAndSubnodeColor__FP10tPAUSEMENUUiUiUiUiUiUib(tPAUSEMENU *menu, unsigned int row, unsigned int column, unsigned int text, unsigned int color, unsigned int selectedColor, unsigned int disabledColor, int center)
{
    if (!PAUSEMENU_SetText__FP10tPAUSEMENUUiUiUib(menu, row, column, text, center)) {
        return 0;
    } else {
        GetNode(menu, row, column)->color = color;
        GetNode(menu, row, column)->selectedColor = selectedColor;
        GetNode(menu, row, column)->disabledColor = disabledColor;
        return PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(menu, row, column, 1);
    }
}
