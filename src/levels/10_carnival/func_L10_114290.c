/* func_L10_114290 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks every group of the object's list and runs the handler on each
 * node of the group's chain, starting after the group's head node.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0F0328.c.
 */

extern void func_L10_113B18(void *node);

typedef struct Item {
    struct Item *link_00;
    char pad_04[0x3C];
    struct Item *next_40;
} Item;

typedef struct Group {
    struct Group *next_00;
    char pad_04[8];
    Item *head_0C;
} Group;

void func_L10_114290(char *object)
{
    Group *group = *(Group **)(object + 8);
    Item *node;

    for (; group != 0; group = group->next_00) {
        for (node = group->head_0C->link_00; node != 0; node = node->next_40) {
            func_L10_113B18(node);
        }
    }
}
