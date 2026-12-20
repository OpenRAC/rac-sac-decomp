/* ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends one 28-byte entry (a kind tag and six words) to the menu's item
 * table when the menu is not flagged full; returns 1 when an entry was
 * added and 0 otherwise.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D84B8.c.
 */

typedef struct Entry {
    char kind;               /* 0x00 */
    char pad_01[3];
    unsigned int a;          /* 0x04 */
    unsigned int b;          /* 0x08 */
    unsigned int c;          /* 0x0C */
    unsigned int d;          /* 0x10 */
    unsigned int e;          /* 0x14 */
    unsigned int f;          /* 0x18 */
} Entry;

typedef struct tICONMENU {
    Entry *items;            /* 0x00 */
    char pad_04[0x50 - 4];
    int flag;                /* 0x50 */
    int count;               /* 0x54 */
} tICONMENU;

int ICONMENU_AddItem__FP9tICONMENUUiUiUiUiUiUi(tICONMENU *menu, unsigned int a, unsigned int b,
                                               unsigned int c, unsigned int d, unsigned int e,
                                               unsigned int f)
{
    if (menu->flag != 0) {
        return 0;
    }
    menu->items[menu->count].kind = 1;
    menu->items[menu->count].c = c;
    menu->items[menu->count].d = d;
    menu->items[menu->count].e = e;
    menu->items[menu->count].f = f;
    menu->items[menu->count].a = a;
    menu->items[menu->count].b = b;
    menu->count = menu->count + 1;
    return 1;
}
