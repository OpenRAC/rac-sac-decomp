/* func_L01_1193E0 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the global list and passes each node's two info words to the helper.
 */

/* Adapted from rac5-sm-decomp src/levels/01_pokitaru/CORE/behaviors/CrateShared/LEVEL_01_1CC288.c. */

typedef struct Info {
    char pad_00[0xC];
    int a_0C;
    char pad_10[0x2C];
    int b_3C;
} Info;

typedef struct Node {
    int pad_00;
    Info *info_04;
    char pad_08[0x34];
    struct Node *next_3C;
} Node;

extern Node *D_L01_003B18EC;
extern void func_L01_119078(int a, int b);

void func_L01_1193E0(void)
{
    Node *node;

    for (node = D_L01_003B18EC; node != 0; node = node->next_3C) {
        func_L01_119078(node->info_04->a_0C, node->info_04->b_3C);
    }
}
