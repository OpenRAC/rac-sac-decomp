/* PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState -- 656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an animation under a label, blending from the node that holds the label
 * now. If the label is not in use yet, the animation is simply played.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__21ApeAnimBlendInOutNode.c.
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

struct ApeAnimCompositor;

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

typedef struct ApeAnimMergeOperatorNode {
    ApeAnimTreeNode node;           /* 0x00 */
    ApeTArray weights;              /* 0x28 */
    unsigned char field_3C;         /* 0x3C */
} ApeAnimMergeOperatorNode;

typedef struct ApeAnimBlendInOutNode {
    int field_00;                   /* 0x00 */
    ApeAnimMergeOperatorNode merge; /* 0x04 */
    char pad_44[4];
    float time;                     /* 0x48 */
    float duration;                 /* 0x4C */
    unsigned char field_50;         /* 0x50 */
} ApeAnimBlendInOutNode;

struct ApeAnimDef;

typedef struct ApeAnimPlayAnimNode {
    int field_00;                   /* 0x00 */
    ApeAnimTreeNode node;           /* 0x04 */
    char pad_2C[0x10];
    int endState;                   /* 0x3C */
} ApeAnimPlayAnimNode;

extern const VMethod _vt$15ApeAnimTreeNode[];
extern const VMethod _vt$24ApeAnimMergeOperatorNode[];
extern const VMethod _vt$21ApeAnimBlendInOutNode[];
extern void *_15ApeAnimTreeNode$s_profileBar;   /* the profiling bar shared by all tree nodes */

extern void *BucketAlloc__6ApeMemUi(unsigned int size);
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
extern void Blend__21ApeAnimBlendInOutNodeP15ApeAnimTreeNodeT1f(ApeAnimBlendInOutNode *self, ApeAnimTreeNode *from,
                                                              ApeAnimTreeNode *to, float duration);
extern ApeAnimPlayAnimNode *CreateAnimNode__17ApeAnimCompositor(ApeAnimCompositor *self);
extern void SetAnimDef__19ApeAnimPlayAnimNodeP10ApeAnimDef(ApeAnimPlayAnimNode *self, struct ApeAnimDef *anim);
extern ApeAnimTreeNode *PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(
    ApeAnimCompositor *self, unsigned int label, struct ApeAnimDef *anim, int endState);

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

static __inline__ void CreateMergeOperatorNode(ApeAnimMergeOperatorNode *self)
{
    CreateTreeNode(&self->node);
    self->node.vtable = _vt$24ApeAnimMergeOperatorNode;
    CreateArray(&self->weights, 2);
    self->field_3C = 0;
}

static __inline__ ApeAnimBlendInOutNode *CreateBlendInOutNode(ApeAnimBlendInOutNode *self)
{
    CreateMergeOperatorNode(&self->merge);
    self->merge.node.vtable = _vt$21ApeAnimBlendInOutNode;
    self->merge.field_3C = 1;
    self->field_50 = 0;
    self->time = 0.0f;
    self->duration = 0.0f;
    return self;
}

/* The tree node inside a blend node; no blend node has no tree node. */
static __inline__ ApeAnimTreeNode *BlendTreeNode(ApeAnimBlendInOutNode *self)
{
    return self != 0 ? &self->merge.node : 0;
}

static __inline__ ApeAnimTreeNode *PlayTreeNode(ApeAnimPlayAnimNode *self)
{
    return self != 0 ? &self->node : 0;
}

static __inline__ void SetEndState(ApeAnimPlayAnimNode *self, int endState)
{
    self->endState = endState;
}

ApeAnimTreeNode *PlayAnimBlend__17ApeAnimCompositorUiP10ApeAnimDeffQ219ApeAnimPlayAnimNode8EndState(
    ApeAnimCompositor *self, unsigned int label, struct ApeAnimDef *anim, float duration, int endState)
{
    ApeAnimTreeNode *current;
    ApeAnimTreeNode *parent;
    ApeAnimBlendInOutNode *blend;
    ApeAnimPlayAnimNode *play;

    if (anim == 0)
        return 0;
    ProfileBegin();
    current = FindNode(self, label);
    if (current == 0) {
        ProfileEnd();
        return PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(self, label, anim,
                                                                                            endState);
    }
    parent = current->parent;
    blend = CreateBlendInOutNode(BucketAlloc__6ApeMemUi(sizeof(ApeAnimBlendInOutNode)));
    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(&blend->merge.node, parent);
    play = CreateAnimNode__17ApeAnimCompositor(self);
    SetEndState(play, endState);
    AddChild(parent, BlendTreeNode(blend));
    Blend__21ApeAnimBlendInOutNodeP15ApeAnimTreeNodeT1f(blend, current, PlayTreeNode(play), duration);
    AddLabel(self, label, BlendTreeNode(blend));
    RemoveChild(parent, current, 0);
    SetAnimDef__19ApeAnimPlayAnimNodeP10ApeAnimDef(play, anim);
    ProfileEnd();
    return PlayTreeNode(play);
}
