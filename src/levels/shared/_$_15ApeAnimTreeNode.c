/* _$_15ApeAnimTreeNode -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the node: removes and destroys every child, releases the child array and
 * frees the node itself when asked to. The child to remove is always the first one, but
 * it is still searched for in the array.
 */

typedef struct ApeAnimTreeNode ApeAnimTreeNode;

typedef struct {
    ApeAnimTreeNode **items;        /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} NodeArray;

typedef struct {
    char pad_00[0x10];
    short delta;                    /* 0x10 */
    short index;
    void (*destroy)(void *self, int flags);
} TreeNodeVtable;

struct ApeAnimTreeNode {
    void *field_00;                 /* 0x00 */
    ApeAnimTreeNode *parent;        /* 0x04 */
    void *channelMap;               /* 0x08 */
    NodeArray children;             /* 0x0C */
    void *channels;                 /* 0x20 */
    const TreeNodeVtable *vtable;   /* 0x24 */
};

extern const TreeNodeVtable _vt$15ApeAnimTreeNode;
extern void Delete__t9ApeTArray1ZP15ApeAnimTreeNodei(NodeArray *self, int index);
extern void Destroy__12ApeArrayBase(void *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

static __inline__ unsigned int Count(NodeArray *self)
{
    return self->count;
}

static __inline__ ApeAnimTreeNode **At(NodeArray *self, unsigned int index)
{
    return &self->items[index];
}

static __inline__ void DestroyNode(ApeAnimTreeNode *node)
{
    if (node != 0)
        node->vtable->destroy((char *)node + node->vtable->delta, 3);
}

void _$_15ApeAnimTreeNode(ApeAnimTreeNode *self, int flags)
{
    self->vtable = &_vt$15ApeAnimTreeNode;
    while (Count(&self->children) != 0) {
        ApeAnimTreeNode *child = *At(&self->children, 0);
        unsigned int i;

        for (i = 0; i < Count(&self->children); i++) {
            if (*At(&self->children, i) == child) {
                Delete__t9ApeTArray1ZP15ApeAnimTreeNodei(&self->children, i);
                break;
            }
        }
        DestroyNode(child);
    }
    Destroy__12ApeArrayBase(&self->children);
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
