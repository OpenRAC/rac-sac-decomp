/* Return the active byte of the selected menu. */

struct MenuEntry {
    unsigned char prefix[0xCC];
    unsigned char active;
};

struct PauseMenu {
    struct MenuEntry **entries;
    unsigned int unknown;
    int current;
};

unsigned char PAUSEMENU_IsCurrentActive__FP10tPAUSEMENU(const struct PauseMenu *menu)
{
    return menu->entries[menu->current]->active;
}
