/* func_00166A10 -- 124 bytes.
 *
 * A function of the boot executable at 0x00166A10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * With the flag set and the default priority 0xFFFF, constructs the static
 * objects of one source file: the node at 0x30 of the object at 0x001B7EA8, then
 * the list head at 0x001B7F18. Two small functions follow: each makes a list
 * node point to itself in both directions and clears its data, and the second
 * also sets the priority to 0xFFFFFFFF.
 */

typedef struct ListNode {
    struct ListNode *next;      /* 0x00 */
    struct ListNode *previous;  /* 0x04 */
    void *data;                 /* 0x08 */
} ListNode;

typedef struct PriorityNode {
    ListNode node;              /* 0x00 */
    unsigned int priority;      /* 0x0C */
} PriorityNode;

typedef struct Description {
    char pad_00[0x30];
    PriorityNode node;          /* 0x30 */
    char pad_40[0x30];
} Description;

extern Description D_001B7EA8;
extern ListNode D_001B7F18;

extern void func_0013DA78(ListNode *node);
extern void func_00145588(PriorityNode *node);

static __inline__ void ConstructNode(PriorityNode *self)
{
    func_0013DA78(&self->node);
    func_00145588(self);
}

static __inline__ void ConstructDescription(Description *self)
{
    ConstructNode(&self->node);
}

void func_00166A10(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF && initialize) {
        ConstructDescription(&D_001B7EA8);
        func_0013DA78(&D_001B7F18);
    }
}

void func_00166A60(ListNode *self)
{
    self->next = self;
    self->previous = self;
    self->data = 0;
}

void func_00166A70(PriorityNode *self)
{
    self->node.next = &self->node;
    self->node.previous = &self->node;
    self->priority = 0xFFFFFFFF;
    self->node.data = 0;
}
