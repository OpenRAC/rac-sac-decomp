/* CreateAnimProceduralNode__17ApeAnimCompositor -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a procedural animation node that uses the channels of the compositor.
 * The retail code also clears the shared profiling bar where it is already null.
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

typedef struct ApeAnimCompositor {
    ApeAnimTreeNode node;           /* 0x00 */
} ApeAnimCompositor;

typedef struct ApeAnimProceduralNode {
    int field_00;                   /* 0x00 */
    ApeAnimTreeNode node;           /* 0x04 */
    float time;                     /* 0x2C */
    float duration;                 /* 0x30 */
    ApeTArray first;                /* 0x34 */
    ApeTArray second;               /* 0x48 */
} ApeAnimProceduralNode;

extern const VMethod _vt$15ApeAnimTreeNode[];
extern const VMethod _vt$21ApeAnimProceduralNode[];
extern void *_15ApeAnimTreeNode$s_profileBar;   /* the profiling bar shared by all tree nodes */

extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeTArray *self, unsigned int capacity,
                                                     void *allocator, int clear);
extern void AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(ApeAnimTreeNode *self,
                                                                  ApeAnimTreeNode *source);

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

static __inline__ ApeAnimProceduralNode *CreateProceduralNode(ApeAnimProceduralNode *self)
{
    CreateTreeNode(&self->node);
    self->node.vtable = _vt$21ApeAnimProceduralNode;
    self->time = 0.0f;
    self->duration = 0.0f;
    CreateArray(&self->first, 0);
    CreateArray(&self->second, 0);
    return self;
}

static __inline__ ApeAnimProceduralNode *NewNode(ApeAnimTreeNode *source)
{
    ApeAnimProceduralNode *node = CreateProceduralNode(BucketAlloc__6ApeMemUi(sizeof(ApeAnimProceduralNode)));

    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(&node->node, source);
    return node;
}

ApeAnimProceduralNode *CreateAnimProceduralNode__17ApeAnimCompositor(ApeAnimCompositor *self)
{
    ApeAnimProceduralNode *node;

    ProfileBegin();
    node = NewNode(&self->node);
    ProfileEnd();
    return node;
}
