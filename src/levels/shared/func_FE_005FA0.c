/* func_FE_005FA0 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the offsets stored in a node into addresses by adding the given base,
 * then does the same for every child node.
 */

typedef struct NodeEntry {
    int unk_0;
    int data; /* 0x4 */
} NodeEntry;

typedef struct Node {
    int unk_0;
    int unk_4;
    int unk_8;
    unsigned short childCount; /* 0xC */
    unsigned short entryCount; /* 0xE */
    int *children;             /* 0x10 */
    NodeEntry *entries;        /* 0x14 */
} Node;

void func_FE_005FA0(Node *node, int base)
{
    unsigned int i;

    if (node->unk_4 != 0) {
        node->unk_4 += base;
    }
    if (node->unk_8 != 0) {
        node->unk_8 += base;
    }
    if (node->entries != 0) {
        node->entries = (NodeEntry *)((int)node->entries + base);
    }
    for (i = 0; i < node->entryCount; i++) {
        NodeEntry *entry = &node->entries[i];

        entry->data += base;
    }
    if (node->children != 0) {
        node->children = (int *)((int)node->children + base);
    }
    for (i = 0; i < node->childCount; i++) {
        node->children[i] += base;
        func_FE_005FA0((Node *)node->children[i], base);
    }
}
