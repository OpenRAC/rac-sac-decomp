/* func_0016A0E8 -- 264 bytes.
 *
 * A function of the boot executable at 0x0016A0E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes every node out of a circular list and gives back its name, its data
 * and the node itself, then gives back the list head. Returns 0.
 */

typedef struct Node {
    struct Node *next;          /* 0x00 */
    struct Node *prev;          /* 0x04 */
    void *unk_08;               /* 0x08 */
    int type;                   /* 0x0C */
    int dataType;               /* 0x10 */
    char *name;                 /* 0x14 */
    void *data;                 /* 0x18 */
    int unk_1C;                 /* 0x1C */
    unsigned int size;          /* 0x20 */
    int isUpdated;              /* 0x24 */
    int isUnique;               /* 0x28 */
    int unk_2C;                 /* 0x2C */
} Node;

typedef struct Globals {
    int unk_00;
    void *pool;                 /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern const char D_00202118[];

extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int flags);

static __inline__ void Unlink(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->unk_08 = 0;
}

static __inline__ int Release(Node *node)
{
    if (node->name) {
        func_00138FD8(D_001B7E50->pool, node->name, D_00202118, 90, 0);
        node->name = 0;
    }
    if (node->data) {
        func_00138FD8(D_001B7E50->pool, node->data, D_00202118, 98, 0);
        node->data = 0;
    }
    func_00138FD8(D_001B7E50->pool, node, D_00202118, 102, 0);
    return 0;
}

int func_0016A0E8(Node *list)
{
    Node *node = list->next;

    while (node != list) {
        Node *next = node->next;
        Unlink(node);
        Release(node);
        node = next;
    }
    func_00138FD8(D_001B7E50->pool, list, D_00202118, 186, 0);
    return 0;
}
