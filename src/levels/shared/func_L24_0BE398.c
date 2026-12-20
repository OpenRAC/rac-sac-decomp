/* func_L24_0BE398 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the per-item helper over every 0x98-byte item of every group in the
 * owner's list.
 *
 * Adapted from rac5-sm src/levels/01_pokitaru/LEVEL_01_036260.c.
 */

typedef struct Group {
    struct Group *next;
    char pad_04[8];
    char *items;
    int count;
} Group;

extern void func_L24_0BE038(char *item);

void func_L24_0BE398(char *owner)
{
    Group *group = *(Group **)(owner + 8);
    char *item;
    char *end;

    if (group != 0) {
        do {
            item = group->items;
            end = item + group->count * 0x98;
            do {
                func_L24_0BE038(item);
                item += 0x98;
            } while (item != end);
            group = group->next;
        } while (group != 0);
    }
}
