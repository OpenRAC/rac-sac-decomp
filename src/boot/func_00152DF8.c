/* func_00152DF8 -- 164 bytes.
 *
 * A function of the boot executable at 0x00152DF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes a node out of its list, releases its memory, lowers the count of the
 * object and numbers the remaining entries again. Returns 37 without a node
 * and 39 when the node belongs to another object.
 */

typedef struct Object {
    char pad_00[0xFC];
    int count;               /* 0xFC */
} Object;

typedef struct Node {
    struct Node *next;       /* 0x00 */
    struct Node *previous;   /* 0x04 */
    void *data;              /* 0x08 */
    unsigned int field_0C;
    char pad_10[0x20 - 0x10];
    Object *owner;           /* 0x20 */
} Node;

typedef struct Globals {
    int field_00;
    void *pool;              /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern char D_002011D0[];
extern void func_00138FD8(void *pool, void *memory, const char *file, int line, unsigned int type);
extern int func_001530B0(Object *self);

static __inline__ int Release(Object *self, Node *node, int keepNumbers)
{
    if (!node) return 37;
    if (self != node->owner) return 39;
    node->previous->next = node->next;
    node->next->previous = node->previous;
    node->field_0C = 0xFFFFFFFF;
    node->previous = node;
    node->next = node;
    node->data = 0;
    func_00138FD8(D_001B7E50->pool, node, D_002011D0, 2955, 0);
    self->count--;
    if (!keepNumbers) func_001530B0(self);
    return 0;
}

int func_00152DF8(Object *self, Node *node)
{
    return Release(self, node, 0);
}
