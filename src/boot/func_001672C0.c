/* func_001672C0 -- 116 bytes.
 *
 * A function of the boot executable at 0x001672C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static objects of one source file: with the flag set and the
 * priority 0xFFFF, sets up the list node at 0x30 of the description D_001B7FD8.
 * The unit also holds the next two functions, which make a list node empty:
 * func_00167308 links the node to itself and clears its data, func_00167318
 * also sets its priority to -1.
 */

typedef struct Node {
    struct Node *next;      /* 0x0 */
    struct Node *previous;  /* 0x4 */
    void *data;             /* 0x8 */
} Node;

typedef struct PriorityNode {
    Node node;              /* 0x0 */
    unsigned int priority;  /* 0xC */
} PriorityNode;

typedef struct Description {
    const char *name;       /* 0x00 */
    unsigned int version;   /* 0x04 */
    int unk_08;
    int unk_0C;             /* 0x0C */
    int (*open)();          /* 0x10 */
    int (*close)();         /* 0x14 */
    int (*read)();          /* 0x18 */
    int unk_1C;
    int (*setPosition)();   /* 0x20 */
    int unk_24[3];
    PriorityNode node;      /* 0x30 */
    int type;               /* 0x40 */
    int size;               /* 0x44 */
    int unk_48[10];
} Description;              /* 0x70 */

extern Description D_001B7FD8;
extern void func_0013DA78(Node *node);
extern void func_00145588(PriorityNode *node);

static __inline__ void ConstructPriorityNode(PriorityNode *self)
{
    func_0013DA78(&self->node);
    func_00145588(self);
}

static __inline__ void ConstructDescription(Description *self)
{
    ConstructPriorityNode(&self->node);
}

void func_001672C0(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF && initialize) ConstructDescription(&D_001B7FD8);
}

void func_00167308(Node *node)
{
    node->next = node;
    node->previous = node;
    node->data = 0;
}

void func_00167318(PriorityNode *self)
{
    self->node.next = &self->node;
    self->priority = -1;
    self->node.previous = &self->node;
    self->node.data = 0;
}
