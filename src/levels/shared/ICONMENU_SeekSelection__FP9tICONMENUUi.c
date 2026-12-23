/* ICONMENU_SeekSelection__FP9tICONMENUUi -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the selection of an icon menu to the next enabled item in the pressed
 * direction and starts the scroll towards it. Returns whether one was found.
 */

typedef struct IconMenuItem {
    unsigned char enabled;          /* 0x00 */
    char pad_01[0x1B];
} IconMenuItem;

typedef struct tICONMENU {
    IconMenuItem *items;            /* 0x00 */
    unsigned int count;             /* 0x04 */
    int unk_08;                     /* 0x08 */
    int selected;                   /* 0x0C */
    int target;                     /* 0x10 */
    char pad_14[0x18];
    unsigned int flags;             /* 0x2C: 1 horizontal, 2 reversed */
    char pad_30[0x20];
    int state;                      /* 0x50 */
} tICONMENU;

extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

int ICONMENU_SeekSelection__FP9tICONMENUUi(tICONMENU *menu, unsigned int buttons)
{
    int step = 0;
    int found = 0;
    int index = menu->selected;

    if (menu->flags & 1) {
        if (buttons & 3) {
            if (menu->flags & 2)
                step = (buttons & 2) ? 1 : -1;
            else
                step = (buttons & 2) ? -1 : 1;
        }
    } else {
        if (buttons & 0xC) {
            if (menu->flags & 2)
                step = (buttons & 4) ? 1 : -1;
            else
                step = (buttons & 4) ? -1 : 1;
        }
    }
    if (!menu->items[index].enabled)
        step = 1;

    if (step != 0) {
        do {
            index += step;
            if (index < 0)
                index = menu->count - 1;
            if (index >= menu->count)
                index = 0;
            if (menu->items[index].enabled)
                found = 1;
            if (index == menu->selected)
                break;
        } while (!found);
    }

    if (found) {
        if (menu->count > 1) {
            menu->state = step < 0 ? 3 : 2;
            HUDSOUND_Play__F9eHUDSOUND(8);
        }
        menu->target = index;
    }
    return found;
}
