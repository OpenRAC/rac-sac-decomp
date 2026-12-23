/* func_L05_0DDB60 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks every group of the owner and steps through its items without touching
 * them. The retail code keeps this walk although it has no effect.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_153F50.c.
 */

typedef struct Item {
    char pad00[0x3C];
} Item;

typedef struct Group {
    struct Group *next;
    char pad04[8];
    Item *items;
    int count;
} Group;

typedef struct Owner {
    char pad00[8];
    Group *groups;
} Owner;

void func_L05_0DDB60(Owner *owner)
{
    Group *g;
    Item *item;
    Item *end;

    for (g = owner->groups; g != 0; g = g->next) {
        item = g->items;
        end = item + g->count;
        do {
            item++;
        } while (item != end);
    }
}
