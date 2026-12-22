/* ICONMENU_Update__FP9tICONMENUUi -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates an icon menu: starts it, moves the selection or slides the icons to the next one.
 * Returns whether the menu is busy.
 */

typedef struct tICONMENU {
    int pad0;
    int ready;
    int pad8;
    int selected;
    int target;
    int pad14[2];
    float speed;
    float width;
    float offset;
    int pad28[10];
    int state;
} tICONMENU;

extern void ICONMENU_SeekSelection__FP9tICONMENUUi(tICONMENU *menu, unsigned int buttons);

int ICONMENU_Update__FP9tICONMENUUi(tICONMENU *menu, unsigned int buttons)
{
    int state;

    if (menu->ready == 0)
        menu->state = -2;
    state = menu->state;
    switch (state) {
    case 1:
        ICONMENU_SeekSelection__FP9tICONMENUUi(menu, buttons);
        break;
    case 3:
        menu->offset += menu->speed;
        if (menu->offset > menu->width) {
            menu->state = 1;
            menu->selected = menu->target;
            menu->offset = 0.0f;
        }
        break;
    case 2:
        menu->offset -= menu->speed;
        if (menu->offset < -menu->width) {
            menu->state = 1;
            menu->selected = menu->target;
            menu->offset = 0.0f;
        }
        break;
    case -2:
    case -1:
    case 0:
        break;
    }
    return state != 1;
}
