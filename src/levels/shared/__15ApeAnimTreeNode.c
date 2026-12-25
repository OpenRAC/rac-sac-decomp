/* __15ApeAnimTreeNode -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the base part of an animation tree node: unlinked and with an empty array of children.
 */

typedef struct ApeAllocator ApeAllocator;

/* Growing array: storage, counts, allocator. */
typedef struct ApeArrayBase {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    ApeAllocator *allocator;        /* 0x08 */
    unsigned short elementSize;     /* 0x0C */
    unsigned short pad_0E;
    int ownsItems;                  /* 0x10 */
} ApeArrayBase;

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int count, ApeAllocator *allocator, int flag);

static __inline__ void InitArray(ApeArrayBase *array, int elementSize)
{
    array->items = 0;
    array->count = 0;
    array->capacity = 0;
    array->allocator = 0;
    array->ownsItems = 0;
    array->elementSize = elementSize;
}

typedef struct ApeVirtual {
    short delta;
    short index;
    void *function;
} ApeVirtual;

typedef struct ApeAnimTreeNode {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    int field_08;                   /* 0x08 */
    ApeArrayBase children;          /* 0x0C */
    int field_20;                   /* 0x20 */
    const ApeVirtual *vtable;       /* 0x24 */
} ApeAnimTreeNode;

extern const ApeVirtual _vt$15ApeAnimTreeNode[];

ApeAnimTreeNode *__15ApeAnimTreeNode(ApeAnimTreeNode *self)
{
    self->vtable = _vt$15ApeAnimTreeNode;
    self->field_00 = 0;
    self->field_04 = 0;
    self->field_08 = 0;
    InitArray(&self->children, 4);
    Create__12ApeArrayBaseUiP12ApeAllocatorb(&self->children, 0, 0, 0);
    self->field_20 = 0;
    return self;
}
