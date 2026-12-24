/* func_0016D8E8 -- 80 bytes.
 *
 * A function of the boot executable at 0x0016D8E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the description with the given handle in the circular list whose head
 * is the description at offset 0x190 of the object, and stores it through the
 * last argument. Returns 0, 37 without a place for the result, or 67 when
 * there is no such description, with 0 stored.
 * The retail code tests each link for null when it goes from the link to its
 * description, and so does this.
 */

typedef struct Node {
    struct Node *next;          /* 0x0 */
    struct Node *previous;      /* 0x4 */
    void *data;                 /* 0x8 */
} Node;

typedef struct Description {
    char pad_00[0x30];
    Node node;                  /* 0x30 */
    char pad_3C[0x10];
    unsigned int handle;        /* 0x4C */
    char pad_50[0x20];
} Description;                 /* 0x70 */

typedef struct Factory {
    char pad_000[0x190];
    Description list;           /* 0x190 */
} Factory;

static __inline__ Description *FromNode(Node *node)
{
    return node ? (Description *)((char *)node - 0x30) : 0;
}

int func_0016D8E8(Factory *self, unsigned int handle, Description **out)
{
    Description *description;

    if (!out) return 37;
    *out = 0;
    for (description = FromNode(self->list.node.next); description != &self->list; description = FromNode(description->node.next)) {
        if (description->handle == handle) {
            *out = description;
            return 0;
        }
    }
    return 67;
}
