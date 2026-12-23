/* __13ApeAnimIKNodeP11ApeInstance -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__24ApeAnimAdditiveInOutNode.c.
 *
 * Constructs an inverse kinematics node of an animation tree for the given instance.
 */

struct ApeAllocator;
struct ApeInstance;

typedef struct ApeArray {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    unsigned int flags;             /* 0x08 */
    unsigned short elementSize;     /* 0x0C */
    struct ApeAllocator *allocator; /* 0x10 */
} ApeArray;

typedef struct ApeAnimIKNode {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    int field_08;                   /* 0x08 */
    ApeArray children;              /* 0x0C */
    int field_20;                   /* 0x20 */
    const unsigned char *vtable;    /* 0x24 */
    char solver[0x40];              /* 0x28 */
    struct ApeInstance *instance;   /* 0x68 */
    char pad_6C[0x24];
    ApeArray array_90;              /* 0x90 */
} ApeAnimIKNode;

extern const unsigned char _vt$15ApeAnimTreeNode[];
extern const unsigned char _vt$13ApeAnimIKNode[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(
    ApeArray *self, unsigned int capacity, struct ApeAllocator *allocator, int clear);
extern void *__18ApePointMassSolverP6ApeObj(void *self, struct ApeInstance *object);

static __inline__ void InitArray(ApeArray *self, int elementSize)
{
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->flags = 0;
    self->allocator = 0;
    self->elementSize = elementSize;
}

ApeAnimIKNode *__13ApeAnimIKNodeP11ApeInstance(ApeAnimIKNode *self, struct ApeInstance *instance)
{
    self->vtable = _vt$15ApeAnimTreeNode;
    self->field_00 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    InitArray(&self->children, 4);
    Create__12ApeArrayBaseUiP12ApeAllocatorb(&self->children, 0, 0, 0);
    self->field_20 = 0;
    self->vtable = _vt$13ApeAnimIKNode;
    __18ApePointMassSolverP6ApeObj(self->solver, instance);
    self->instance = instance;
    InitArray(&self->array_90, 4);
    return self;
}
