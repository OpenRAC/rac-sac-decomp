/* func_L05_0DDB60 -- 80 bytes. LEVEL5.REL 0x0DDB60 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: empty loop:: do { item++; } while (item != end); stepping
 * over items without touching them.
 *
 * Walks every group of the owner and steps through each group's 0x3C-byte
 * items without touching them.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_153F50.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct Item {
    char pad_00[0x3C];
} Item;

typedef struct Group {
    struct Group *next_00;
    char pad_04[8];
    Item *items_0C;
    int count_10;
} Group;

typedef struct Owner {
    char pad_00[8];
    Group *groups_08;
} Owner;

void func_L05_0DDB60(Owner *owner)
{
    Group *g;
    Item *item;
    Item *end;

    for (g = owner->groups_08; g != 0; g = g->next_00) {
        item = g->items_0C;
        end = item + g->count_10;
        do {
            item++;
        } while (item != end);
    }
}
