/* func_L10_1134F0 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks every group of the object's list and runs the node handler on each
 * node of the group's chain, following the link stored at offset 0x5C.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0F0328.c.
 */

typedef struct Node {
    char pad_00[0x5C];
    struct Node *next_5C;
} Node;

typedef struct Head {
    Node *first_00;
} Head;

typedef struct Group {
    struct Group *next_00;
    char pad_04[8];
    Head *head_0C;
} Group;

extern void func_L10_112B20(void *node);

void func_L10_1134F0(char *object)
{
    Group *group = *(Group **)(object + 8);
    Node *node;

    for (; group != 0; group = group->next_00) {
        for (node = group->head_0C->first_00; node != 0; node = node->next_5C) {
            func_L10_112B20(node);
        }
    }
}
