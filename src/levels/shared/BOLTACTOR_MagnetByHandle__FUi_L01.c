/* BOLTACTOR_MagnetByHandle__FUi -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the actor-list nodes and starts the magnet-enter state on each
 * matching 0x9C-byte actor entry.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_154D58.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;

typedef struct Node {
    struct Node *next;          /* 0x00 */
    char pad[8];                /* 0x04 */
    char *entries;              /* 0x0C */
    u32 count;                  /* 0x10 */
} Node;

extern Node *D_L01_003AADA4;
extern void BOLTACTOR_StateMagnetEnter__FP15BOLTACTOR_Actor(void *self);

void BOLTACTOR_MagnetByHandle__FUi(u32 key)
{
    Node *node = D_L01_003AADA4;
    while (node != 0) {
        char *entry = node->entries;
        char *end = entry + node->count * 0x9C;
        do {
            if (*(u16 *)(entry + 0x14) == 2 && *(int *)(entry + 0x70) == key)
                BOLTACTOR_StateMagnetEnter__FP15BOLTACTOR_Actor(entry);
            entry += 0x9C;
        } while (entry != end);
        node = node->next;
    }
}
