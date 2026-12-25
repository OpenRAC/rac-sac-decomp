/* RemoveDeletableChildren__15ApeAnimTreeNode -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets every child prune its own children, then replaces each deletable child by the
 * node that takes its place, or removes it when there is none. A replaced child is tested
 * for null again before it is destroyed.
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
    short delta;
    short index;
    void (*func)(void *self, int flags);
} DestroyEntry;

typedef struct {
    short delta;
    short index;
    void (*func)(void *self, ApeAnimTreeNode *child, int destroy);
} RemoveEntry;

typedef struct {
    short delta;
    short index;
    ApeAnimTreeNode *(*func)(void *self);
} ReplacementEntry;

typedef struct {
    short delta;
    short index;
    int (*func)(void *self);
} QueryEntry;

typedef struct {
    short delta;
    short index;
    void (*func)(void *self);
} PruneEntry;

typedef struct {
    char pad_00[0x10];
    DestroyEntry destroy;           /* 0x10 */
    char pad_18[0x10];
    RemoveEntry removeNode;         /* 0x28 */
    char pad_30[0x40];
    ReplacementEntry replacement;   /* 0x70 */
    QueryEntry isDeletable;         /* 0x78 */
    PruneEntry prune;               /* 0x80 */
} TreeNodeVtable;

struct ApeAnimTreeNode {
    void *field_00;                 /* 0x00 */
    ApeAnimTreeNode *parent;        /* 0x04 */
    void *channelMap;               /* 0x08 */
    NodeArray children;             /* 0x0C */
    void *channels;                 /* 0x20 */
    TreeNodeVtable *vtable;         /* 0x24 */
};

#define CALL(object, method) \
    (object)->vtable->method.func((char *)(object) + (object)->vtable->method.delta)
#define CALL1(object, method, a) \
    (object)->vtable->method.func((char *)(object) + (object)->vtable->method.delta, a)
#define CALL2(object, method, a, b) \
    (object)->vtable->method.func((char *)(object) + (object)->vtable->method.delta, a, b)

static __inline__ ApeAnimTreeNode **At(NodeArray *self, unsigned int index)
{
    return &self->items[index];
}

static __inline__ void DestroyNode(ApeAnimTreeNode *node)
{
    if (node != 0)
        CALL1(node, destroy, 3);
}

void RemoveDeletableChildren__15ApeAnimTreeNode(ApeAnimTreeNode *self)
{
    unsigned int i;

    for (i = 0; i < self->children.count; i++) {
        if (*At(&self->children, i) != 0) {
            CALL(*At(&self->children, i), prune);
            if (CALL(*At(&self->children, i), isDeletable)) {
                ApeAnimTreeNode *next = CALL(*At(&self->children, i), replacement);

                if (next != 0) {
                    next->parent = self;
                    DestroyNode(*At(&self->children, i));
                    *At(&self->children, i) = next;
                } else {
                    CALL2(self, removeNode, *At(&self->children, i), 1);
                    i--;
                }
            }
        } else {
            CALL2(self, removeNode, 0, 1);
        }
    }
}
