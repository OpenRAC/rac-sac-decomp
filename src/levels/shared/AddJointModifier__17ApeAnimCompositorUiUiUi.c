/* AddJointModifier__17ApeAnimCompositorUiUiUi -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a joint modifier node above the node with the given label and connects
 * it to the rotation channels of a joint and of a second, reference joint.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__24ApeAnimJointModifierNode.c.
 */

typedef struct ApeTArray {
    void *items;                    /* 0x00 */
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

typedef struct ApeAnimChannel {
    char pad_00[0x2C];
    const VMethod *vtable;          /* 0x2C */
} ApeAnimChannel;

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

/* The profiling bar shared by all tree nodes. */
typedef struct ProfileBarHolder {
    void *bar;
} ProfileBarHolder;

typedef struct AQuat {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) AQuat;

typedef struct AMtx {
    char bytes[0x40];
} AMtx;

typedef struct ApeAnimJointModifierNode {
    ApeAnimTreeNode node;           /* 0x00 */
    AQuat rotation;                 /* 0x30 */
    ApeAnimChannel *joint;          /* 0x40 */
    ApeAnimChannel *reference;      /* 0x44 */
    void *instance;                 /* 0x48 */
} ApeAnimJointModifierNode;

#define CHANNEL_ROTATION 0x13DB7

extern const VMethod _vt$15ApeAnimTreeNode[];
extern const VMethod _vt$24ApeAnimJointModifierNode[];
extern const AMtx _9AMtxConst$IDENTITY;
extern ProfileBarHolder _15ApeAnimTreeNode$s_profileBar;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeTArray *self, unsigned int capacity,
                                                     void *allocator, int clear);
extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(LabelMap *map, const unsigned int *key,
                                                                 int *index);
extern void Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(LabelMap *map,
                                                                           const unsigned int *key,
                                                                           ApeAnimTreeNode *node);
extern void Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(ApeTArray *self,
                                                                       ApeAnimTreeNode *const *value);
extern void RemoveLabel__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int label);
extern void AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(ApeAnimTreeNode *self,
                                                                  ApeAnimTreeNode *source);
extern AQuat *__5AQuatRC4AMtx(AQuat *self, const AMtx *matrix);

/* Calls virtual method N of an object. */
#define VTHIS(obj, n) ((char *)(obj) + (obj)->vtable[n].delta)

static __inline__ void ProfileBegin(void)
{
    if (_15ApeAnimTreeNode$s_profileBar.bar == 0)
        _15ApeAnimTreeNode$s_profileBar.bar = 0;
}

static __inline__ void ProfileEnd(void)
{
    if (_15ApeAnimTreeNode$s_profileBar.bar == 0)
        _15ApeAnimTreeNode$s_profileBar.bar = 0;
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
    self->allocator = 0;
    self->flags = 0;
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

static __inline__ ApeAnimChannel *GetChannel(ApeAnimTreeNode *self, unsigned int id)
{
    return ((ApeAnimChannel *(*)())self->vtable[10].func)(VTHIS(self, 10), id);
}

static __inline__ ApeAnimChannel *GetSibling(ApeAnimChannel *self, unsigned int type)
{
    return ((ApeAnimChannel *(*)())self->vtable[6].func)(VTHIS(self, 6), type);
}

static __inline__ ApeAnimJointModifierNode *CreateJointModifierNode(ApeAnimJointModifierNode *self)
{
    CreateTreeNode(&self->node);
    self->node.vtable = _vt$24ApeAnimJointModifierNode;
    __5AQuatRC4AMtx(&self->rotation, &_9AMtxConst$IDENTITY);
    self->joint = 0;
    self->reference = 0;
    self->instance = 0;
    return self;
}

static __inline__ void SetJoint(ApeAnimJointModifierNode *self, unsigned int id)
{
    self->joint = GetChannel(self->node.parent, id);
    if (self->joint != 0)
        self->joint = GetSibling(self->joint, CHANNEL_ROTATION);
}

static __inline__ void SetReference(ApeAnimJointModifierNode *self, unsigned int id)
{
    self->reference = GetChannel(self->node.parent, id);
    if (self->reference != 0)
        self->reference = GetSibling(self->reference, CHANNEL_ROTATION);
}

ApeAnimJointModifierNode *AddJointModifier__17ApeAnimCompositorUiUiUi(ApeAnimCompositor *self, unsigned int label,
                                                                    unsigned int joint, unsigned int reference)
{
    ApeAnimTreeNode *target;
    ApeAnimTreeNode *parent;
    ApeAnimJointModifierNode *modifier;

    ProfileBegin();
    target = FindNode(self, label);
    if (target == 0) {
        ProfileEnd();
        return 0;
    }
    parent = target->parent;
    modifier = CreateJointModifierNode(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeAnimJointModifierNode), 0, 16));
    AddLabel(self, label, &modifier->node);
    RemoveChild(parent, target, 0);
    AddChild(parent, &modifier->node);
    AddChild(&modifier->node, target);
    SetJoint(modifier, joint);
    SetReference(modifier, reference);
    modifier->instance = self->instance;
    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(&modifier->node, parent);
    ProfileEnd();
    return modifier;
}
