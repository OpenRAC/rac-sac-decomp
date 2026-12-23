/* RemoveNode__15ApeAnimTreeNodeP15ApeAnimTreeNodeb -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a child from the node's child list and, when asked to, destroys
 * it through its virtual destructor.
 */
typedef struct ApeAnimTreeNode ApeAnimTreeNode;

typedef struct ApeAnimTreeNodeVtable {
    char pad_00[0x10];
    short thisOffset;                     /* 0x10 */
    short unk_12;                         /* 0x12 */
    void (*destroy)(void *self, int arg); /* 0x14 */
} ApeAnimTreeNodeVtable;

typedef struct ApeTArray {
    ApeAnimTreeNode **items;   /* 0x00 */
    unsigned short count;      /* 0x04 */
    unsigned short capacity;   /* 0x06 */
    void *allocator;           /* 0x08 */
    short itemSize;            /* 0x0C */
    int flags;                 /* 0x10 */
} ApeTArray;

struct ApeAnimTreeNode {
    char pad_00[0x0C];
    ApeTArray children;            /* 0x0C */
    char pad_20[0x04];
    ApeAnimTreeNodeVtable *vtable; /* 0x24 */
};

extern void Delete__t9ApeTArray1ZP15ApeAnimTreeNodei(ApeTArray *self, int index);

static __inline__ int Count(ApeTArray *self)
{
    return self->count;
}

static __inline__ ApeAnimTreeNode **At(ApeTArray *self, unsigned int i)
{
    return &self->items[i];
}

void RemoveNode__15ApeAnimTreeNodeP15ApeAnimTreeNodeb(ApeAnimTreeNode *self, ApeAnimTreeNode *child,
                                                      int destroy)
{
    unsigned int i;

    for (i = 0; i < Count(&self->children); i++) {
        if (*At(&self->children, i) == child) {
            Delete__t9ApeTArray1ZP15ApeAnimTreeNodei(&self->children, i);
            break;
        }
    }
    if (destroy) {
        if (child)
            child->vtable->destroy((char *)child + child->vtable->thisOffset, 3);
    }
}
