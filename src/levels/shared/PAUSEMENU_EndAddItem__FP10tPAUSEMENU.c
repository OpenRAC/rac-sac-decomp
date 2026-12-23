/* PAUSEMENU_EndAddItem__FP10tPAUSEMENU -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the menu row that is being collected. It returns 0 when no row is
 * open or when the cursor passes the limit, in which case the cursor is set
 * back to the limit, and 1 otherwise.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_0BA070.c.
 */

typedef struct {
    unsigned int item;
    unsigned int group;
    unsigned int element_08;
    unsigned char flag;
    char pad_0D[3];
    unsigned int text;
    unsigned int element_14;
    char pad_18[0x18];
} Cell;

typedef struct {
    Cell cells[4];
    char pad_C0[0x24];
} Row;

typedef struct {
    char pad_00[0x28];
    Row *limit;
    Row *cursor;
    int state;
    int count;
    unsigned int used;
} Menu;

int PAUSEMENU_EndAddItem__FP10tPAUSEMENU(Menu *menu)
{
    unsigned int i;

    if (menu->state != 1)
        return 0;
    for (i = menu->used; i < 4; i++) {
        Row *row = menu->cursor;

        row->cells[i].element_08 = 0xFFFFFFFF;
        row->cells[i].element_14 = 0xFFFFFFFF;
        row->cells[i].text = 0;
        row->cells[i].flag = 0;
        row->cells[i].item = 0;
        row->cells[i].group = 0xFFFFFFFF;
    }
    menu->count++;
    menu->cursor++;
    if (menu->cursor > menu->limit) {
        menu->cursor = menu->limit;
        return 0;
    }
    menu->state = 0;
    return 1;
}
