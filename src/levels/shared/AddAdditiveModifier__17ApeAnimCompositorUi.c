/* AddAdditiveModifier__17ApeAnimCompositorUi -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts an adding node in the tree at the place of the node with the given label, which
 * becomes its first child with full weight. Returns the new node, or null when the
 * label is unknown. The retail code also clears the shared profiling bar
 * where it is already null.
 */

typedef struct ApeTArray {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    unsigned int size : 30;         /* 0x08 */
    unsigned int clear : 1;
    unsigned int unk_08_31 : 1;
    unsigned short itemSize;        /* 0x0C */
    void *allocator;                /* 0x10 */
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
    void *instance;                 /* 0x08 */
    ApeTArray children;             /* 0x0C */
    int activeChild;                /* 0x20 */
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

typedef struct ApeAnimAddOperatorNode {
    ApeAnimTreeNode node;           /* 0x00 */
    ApeTArray weights;              /* 0x28 */
} ApeAnimAddOperatorNode;

extern const VMethod _vt$15ApeAnimTreeNode[];
extern const VMethod _vt$22ApeAnimAddOperatorNode[];
extern void *_15ApeAnimTreeNode$s_profileBar;   /* the profiling bar shared by all tree nodes */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern unsigned int AddNode__22ApeAnimAddOperatorNodeP15ApeAnimTreeNodef(ApeAnimAddOperatorNode *self, ApeAnimTreeNode *node, float weight);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeTArray *self, unsigned int capacity,
                                                     void *allocator, int clear);
extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(LabelMap *map, const unsigned int *key,
                                                                 int *index);
extern void Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(LabelMap *map,
                                                                           const unsigned int *key,
                                                                           ApeAnimTreeNode *node);
extern int Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(ApeTArray *self,
                                                                       ApeAnimTreeNode *const *value);
extern void RemoveLabel__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int label);
extern void AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(ApeAnimTreeNode *self,
                                                                  ApeAnimTreeNode *source);

/* The object pointer adjusted for virtual method n. */
#define VTHIS(obj, n) ((char *)(obj) + (obj)->vtable[n].delta)

static __inline__ void ProfileBegin(void)
{
    if (_15ApeAnimTreeNode$s_profileBar == 0)
        _15ApeAnimTreeNode$s_profileBar = 0;
}

static __inline__ void ProfileEnd(void)
{
    if (_15ApeAnimTreeNode$s_profileBar == 0)
        _15ApeAnimTreeNode$s_profileBar = 0;
}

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

static __inline__ void AddChild(ApeAnimTreeNode *self, ApeAnimTreeNode *child)
{
    Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(&self->children, &child);
    if (child != 0)
        child->parent = self;
}

static __inline__ void RemoveChild(ApeAnimTreeNode *self, ApeAnimTreeNode *child, int destroy)
{
    self->vtable[5].func(VTHIS(self, 5), child, destroy);
}

static __inline__ void CreateArray(ApeTArray *self, unsigned int capacity)
{
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->size = 0;
    self->clear = 0;
    self->unk_08_31 = 0;
    self->allocator = 0;
    self->itemSize = 4;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(self, capacity, 0, 0);
}

static __inline__ void CreateTreeNode(ApeAnimTreeNode *self)
{
    self->vtable = _vt$15ApeAnimTreeNode;
    self->label = 0;
    self->parent = 0;
    self->instance = 0;
    CreateArray(&self->children, 0);
    self->activeChild = 0;
}

static __inline__ ApeAnimAddOperatorNode *CreateAddOperatorNode(ApeAnimAddOperatorNode *self)
{
    CreateTreeNode(&self->node);
    self->node.vtable = _vt$22ApeAnimAddOperatorNode;
    CreateArray(&self->weights, 2);
    return self;
}

static __inline__ void *NewObject(unsigned int size)
{
    return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
}

static __inline__ ApeAnimAddOperatorNode *NewNode(ApeAnimTreeNode *source)
{
    ApeAnimAddOperatorNode *node = CreateAddOperatorNode(NewObject(sizeof(ApeAnimAddOperatorNode)));

    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(&node->node, source);
    return node;
}

ApeAnimAddOperatorNode *AddAdditiveModifier__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int label)
{
    ApeAnimTreeNode *current;
    ApeAnimTreeNode *parent;
    ApeAnimAddOperatorNode *modifier;

    ProfileBegin();
    current = FindNode(self, label);
    if (current == 0) {
        ProfileEnd();
        return 0;
    }
    parent = current->parent;
    modifier = NewNode(parent);
    AddLabel(self, label, &modifier->node);
    RemoveChild(parent, current, 0);
    AddChild(parent, &modifier->node);
    AddNode__22ApeAnimAddOperatorNodeP15ApeAnimTreeNodef(modifier, current, 1.0f);
    ProfileEnd();
    return modifier;
}
