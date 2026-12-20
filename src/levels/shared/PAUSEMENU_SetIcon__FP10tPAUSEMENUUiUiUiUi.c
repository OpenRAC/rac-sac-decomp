/* PAUSEMENU_SetIcon__FP10tPAUSEMENUUiUiUiUi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the icon fields of one slot of a menu item; returns 0 for an out-of-range item.
 */

struct PauseMenuSlot {
    char pad_00[0x10];
    unsigned int icon;          /* 0x10 */
    char pad_14[0x18];
    unsigned int iconParam;     /* 0x2C */
};

struct PauseMenuItem {
    struct PauseMenuSlot slots[4];  /* 0x00 */
};

struct tPAUSEMENU {
    struct PauseMenuItem **items;   /* 0x0 */
    unsigned int numItems;          /* 0x4 */
};

int PAUSEMENU_SetIcon__FP10tPAUSEMENUUiUiUiUi(struct tPAUSEMENU *menu, unsigned int index,
                unsigned int slot, unsigned int icon, unsigned int param)
{
    if (index >= menu->numItems)
        return 0;
    menu->items[index]->slots[slot].icon = icon;
    menu->items[index]->slots[slot].iconParam = param;
    return 1;
}
