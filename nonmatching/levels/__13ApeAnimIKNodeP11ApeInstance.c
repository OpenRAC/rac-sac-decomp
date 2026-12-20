/* __13ApeAnimIKNodeP11ApeInstance -- 192 bytes. FE.REL 0x0E95E8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xA8; 4 of 48 words differ.
 * Only the tail differs. After the epilogue loads, retail issues the zero
 * stores for the second array's fields with the allocator pointer store
 * last, while the attempt emits the allocator store first and the others
 * after it. The mismatch class is store scheduling.
 *
 * Constructor for the animation IK node. It sets the base tree-node vtable
 * and zeroed fields, initialises the embedded array header and calls the
 * array Create routine, installs the IK vtable, constructs the embedded
 * point-mass solver, stores the instance pointer, and zero-initialises a
 * second array header.
 *
 * Reopen by changing how the second array's header is cleared, for example
 * assigning the whole header from a zero-initialised local or through one
 * helper call. Assigning the allocator last in the source is already how it
 * reads, so that alone is not a new lever. Also reopen when a matched
 * sibling constructor with the same trailing array initialisation is
 * available to copy the pattern from.
 */
struct ApeAllocator;

struct AnimArray {
    void *items;
    unsigned short count;
    unsigned short capacity;
    unsigned int flags;
    unsigned short element_size;
    struct ApeAllocator *allocator;
};

struct ApeAnimIKNode {
    int field_0;                /* 0x00 */
    int field_4;                /* 0x04 */
    int field_8;                /* 0x08 */
    struct AnimArray array_c;   /* 0x0C */
    int field_20;               /* 0x20 */
    unsigned char *vtable_24;   /* 0x24 */
    char solver_28[0x40];       /* 0x28: embedded ApePointMassSolver */
    void *instance_68;          /* 0x68 */
    char pad_6c[0x24];          /* 0x6C */
    struct AnimArray array_90;  /* 0x90 */
};

extern unsigned char _vt$15ApeAnimTreeNode[];
extern unsigned char _vt$13ApeAnimIKNode[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(
    struct AnimArray *array, unsigned int capacity, struct ApeAllocator *allocator, int clear);
extern struct ApeAnimIKNode *__18ApePointMassSolverP6ApeObj(void *self, void *obj);

struct ApeAnimIKNode *__13ApeAnimIKNodeP11ApeInstance(struct ApeAnimIKNode *self, void *inst)
{
    struct AnimArray *array_c;
    struct AnimArray *array_90;

    self->vtable_24 = _vt$15ApeAnimTreeNode;
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    array_c = &self->array_c;
    array_c->items = 0;
    array_c->element_size = 4;
    array_c->count = 0;
    array_c->capacity = 0;
    array_c->flags = 0;
    array_c->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_c, 0, 0, 0);
    self->field_20 = 0;
    self->vtable_24 = _vt$13ApeAnimIKNode;
    __18ApePointMassSolverP6ApeObj(self->solver_28, inst);
    array_90 = &self->array_90;
    self->instance_68 = inst;
    array_90->items = 0;
    array_90->element_size = 4;
    array_90->count = 0;
    array_90->capacity = 0;
    array_90->flags = 0;
    array_90->allocator = 0;
    return self;
}
