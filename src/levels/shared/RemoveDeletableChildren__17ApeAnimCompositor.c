/* RemoveDeletableChildren__17ApeAnimCompositor -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the child nodes that have finished. A child that names a successor is
 * replaced by it, and the successor takes over the label of the child.
 */

typedef struct ApeTArray {
    struct ApeAnimTreeNode **items; /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} ApeTArray;

/* One virtual method: the adjustment of the object pointer, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeAnimTreeNode {
    unsigned int label;             /* 0x00 */
    struct ApeAnimTreeNode *parent; /* 0x04 */
    void *channelMap;               /* 0x08 */
    ApeTArray children;             /* 0x0C */
    void *channels;                 /* 0x20 */
    const VMethod *vtable;          /* 0x24 */
} ApeAnimTreeNode;

typedef struct LabelEntry {
    unsigned int key;               /* 0x0 */
    ApeAnimTreeNode *value;         /* 0x4 */
} LabelEntry;

typedef struct LabelMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    char pad_04[0xC];
    LabelEntry *items;              /* 0x10 */
    int flags;                      /* 0x14 */
    char pad_18[4];
    int lastIndex;                  /* 0x1C */
} LabelMap;

typedef struct ApeAnimCompositor {
    ApeAnimTreeNode node;           /* 0x00 */
    char pad_28[0x28];
    LabelMap labels;                /* 0x50 */
    void *instance;                 /* 0x70 */
} ApeAnimCompositor;

extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(LabelMap *map, const unsigned int *key,
                                                                 int *index);
extern void Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(LabelMap *map,
                                                                           const unsigned int *key,
                                                                           ApeAnimTreeNode *node);
extern void RemoveLabel__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int label);
extern void Remove__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUi(LabelMap *map, const unsigned int *key);

/* The object pointer adjusted for virtual method n. */
#define VTHIS(obj, n) ((char *)(obj) + (obj)->vtable[n].delta)

static __inline__ ApeAnimTreeNode *Find(LabelMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->lastIndex);

    if (index == -1)
        return 0;
    map->lastIndex = index;
    return map->items[index].value;
}

static __inline__ ApeAnimTreeNode *FindNode(ApeAnimCompositor *self, unsigned int label)
{
    return Find(&self->labels, &label);
}

static __inline__ void AddLabel(ApeAnimCompositor *self, unsigned int label, ApeAnimTreeNode *node)
{
    RemoveLabel__17ApeAnimCompositorUi(self, label);
    Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(&self->labels, &label, node);
    node->label = label;
}

static __inline__ void RemoveChild(ApeAnimTreeNode *self, ApeAnimTreeNode *child, int destroy)
{
    self->vtable[5].func(VTHIS(self, 5), child, destroy);
}

/* Moves the map to the entry with the key, if there is one. */
static __inline__ unsigned char Select(LabelMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->lastIndex);

    if (index < 0)
        return 0;
    map->lastIndex = index;
    return 1;
}

static __inline__ void DropLabel(ApeAnimCompositor *self, unsigned int label)
{
    if (Select(&self->labels, &label))
        Remove__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUi(&self->labels, &label);
}

/* Gives the label of a node to another node, or drops it if there is none. */
static __inline__ void MoveLabel(ApeAnimCompositor *self, ApeAnimTreeNode *from, ApeAnimTreeNode *to)
{
    if (FindNode(self, from->label) == from) {
        if (to != 0)
            AddLabel(self, from->label, to);
        else
            DropLabel(self, from->label);
    }
}

static __inline__ void DeleteNode(ApeAnimTreeNode *self)
{
    if (self != 0)
        self->vtable[2].func(VTHIS(self, 2), 3);
}

static __inline__ int RemoveDeletable(ApeAnimTreeNode *self)
{
    return ((int (*)())self->vtable[16].func)(VTHIS(self, 16));
}

static __inline__ int IsDeletable(ApeAnimTreeNode *self)
{
    return ((int (*)())self->vtable[15].func)(VTHIS(self, 15));
}

static __inline__ ApeAnimTreeNode *GetReplacement(ApeAnimTreeNode *self)
{
    return ((ApeAnimTreeNode *(*)())self->vtable[14].func)(VTHIS(self, 14));
}

static __inline__ ApeAnimTreeNode **At(const ApeTArray *self, unsigned int i)
{
    return &self->items[i];
}

static __inline__ ApeAnimTreeNode *GetChild(const ApeAnimTreeNode *self, unsigned int i)
{
    return *At(&self->children, i);
}

void RemoveDeletableChildren__17ApeAnimCompositor(ApeAnimCompositor *self)
{
    unsigned int i;

    for (i = 0; i < self->node.children.count; i++) {
        ApeAnimTreeNode *child = GetChild(&self->node, i);

        RemoveDeletable(child);
        if (IsDeletable(child)) {
            ApeAnimTreeNode *replacement = GetReplacement(child);

            if (replacement != 0) {
                MoveLabel(self, child, replacement);
                replacement->parent = &self->node;
                DeleteNode(child);
                *At(&self->node.children, i) = replacement;
            } else {
                RemoveChild(&self->node, child, 1);
                i--;
            }
        }
    }
}
