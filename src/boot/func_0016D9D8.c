/* func_0016D9D8 -- 220 bytes.
 *
 * A function of the boot executable at 0x0016D9D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the memory used by the object to a tracker, all under kind 3: the
 * size of the object itself, then the size of each entry of its three lists.
 * Returns 0.
 */

typedef struct Node {
    struct Node *next;          /* 0x0 */
    struct Node *previous;      /* 0x4 */
    void *data;                 /* 0x8 */
} Node;

typedef struct PriorityNode {
    Node node;                  /* 0x0 */
    unsigned int priority;      /* 0xC */
} PriorityNode;

typedef struct DescriptionA {
    char pad_00[0x5C];
    Node node;                  /* 0x5C */
    char pad_68[0x14];
    unsigned int handle;        /* 0x7C */
    char pad_80[0xC];
} DescriptionA;                 /* 0x8C */

typedef struct DescriptionB {
    char pad_00[0x30];
    PriorityNode node;          /* 0x30 */
    char pad_40[0xC];
    unsigned int handle;        /* 0x4C */
    char pad_50[0x20];
} DescriptionB;                 /* 0x70 */

typedef struct DescriptionC {
    char pad_00[0x34];
    Node node;                  /* 0x34 */
    char pad_40[0xC];
    unsigned int handle;        /* 0x4C */
    char pad_50[0x54];
} DescriptionC;                 /* 0xA4 */

typedef struct Factory {
    int unk_00;
    char path[0x100];           /* 0x004 */
    DescriptionA listA;         /* 0x104 */
    DescriptionB listB;         /* 0x190 */
    DescriptionC listC;         /* 0x200 */
    void *system;               /* 0x2A4 */
    unsigned int nextHandle;    /* 0x2A8 */
} Factory;

extern void func_001494C8(int *tracker, int kind, int size);

int func_0016D9D8(Factory *self, int *tracker)
{
    Node *node;

    func_001494C8(tracker, 3, sizeof(Factory));
    for (node = self->listB.node.node.next; node != &self->listB.node.node; node = node->next) {
        func_001494C8(tracker, 3, sizeof(DescriptionB));
    }
    for (node = self->listA.node.next; node != &self->listA.node; node = node->next) {
        func_001494C8(tracker, 3, sizeof(DescriptionA));
    }
    for (node = self->listC.node.next; node != &self->listC.node; node = node->next) {
        func_001494C8(tracker, 3, sizeof(DescriptionC));
    }
    return 0;
}
