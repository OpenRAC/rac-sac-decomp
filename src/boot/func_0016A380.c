/* func_0016A380 -- 524 bytes.
 *
 * A function of the boot executable at 0x0016A380; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the nodes of a second circular list into the first one. A node
 * marked as unique whose name is already in the first list only hands its
 * data to the node there, which is marked as updated, and is then given
 * back. Every other node is linked in at the end. A failure to copy the data
 * is ignored. Returns 0.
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

extern int func_00153490(const char *a, const char *b);
extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int flags);
extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern int func_00184670(const void *a, const void *b, unsigned int size);
extern int func_0016AB20(Node *position, Node *node);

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

static __inline__ int SetData(Node *node, const void *data, unsigned int size)
{
    if (node->size == size && !func_00184670(node->data, data, size)) {
        node->isUpdated = 1;
        return 0;
    }
    if (node->data) {
        func_00138FD8(D_001B7E50->pool, node->data, D_00202118, 140, 0);
        node->data = 0;
    }
    node->data = func_00138058(D_001B7E50->pool, size, D_00202118, 144, 0, 0);
    if (!node->data) return 43;
    func_00184704(node->data, data, size);
    node->size = size;
    node->isUpdated = 1;
    return 0;
}

static __inline__ Node *FindName(Node *list, Node *node)
{
    Node *found;
    Node *current;
    for (current = list->next;; current = found->next) {
        if (current == list) {
            found = 0;
            break;
        }
        found = current;
        if (!func_00153490(found->name, node->name)) break;
    }
    return found;
}

int func_0016A380(Node *list, Node *other)
{
    Node *node = other->next;

    while (node != other) {
        Node *next = node->next;
        Unlink(node);
        if (node->isUnique) {
            Node *found = FindName(list, node);
            if (found) {
                SetData(found, node->data, node->size);
                Release(node);
            } else {
                func_0016AB20(list, node);
            }
        } else {
            func_0016AB20(list, node);
        }
        node = next;
    }
    return 0;
}
