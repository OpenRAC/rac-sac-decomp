/* func_0016D478 -- 180 bytes.
 *
 * A function of the boot executable at 0x0016D478; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the object: constructs the three list heads, clears field 0x2A4
 * and the 256-byte text at offset 4, sets field 0x2A8 to 1, then makes each
 * list empty. Returns the object.
 * The constructors already leave the lists empty; the retail code sets them up
 * a second time, and so does this.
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

extern void func_0013DA78(Node *node);
extern void func_00145588(PriorityNode *node);
extern void *func_001848AC(void *to, int value, unsigned int size);

static __inline__ void InitNode(Node *self)
{
    self->next = self;
    self->previous = self;
    self->data = 0;
}

static __inline__ void InitPriorityNode(PriorityNode *self)
{
    self->priority = 0xFFFFFFFF;
    InitNode(&self->node);
}

static __inline__ void ConstructPriorityNode(PriorityNode *self)
{
    func_0013DA78(&self->node);
    func_00145588(self);
}

Factory *func_0016D478(Factory *self)
{
    func_0013DA78(&self->listA.node);
    ConstructPriorityNode(&self->listB.node);
    func_0013DA78(&self->listC.node);
    self->system = 0;
    self->nextHandle = 1;
    func_001848AC(self->path, 0, sizeof(self->path));
    InitNode(&self->listA.node);
    InitPriorityNode(&self->listB.node);
    InitNode(&self->listC.node);
    return self;
}
