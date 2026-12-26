/* PlayAnimAdditive__17ApeAnimCompositorUiP10ApeAnimDefT2fffQ219ApeAnimPlayAnimNode8EndState -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays an animation on top of the one with the given label: puts a node that adds the
 * two in its place in the tree. The base animation is not used. A duration of 0 stands
 * for the length of the animation. Returns the node that plays the animation, or null
 * when the label is unknown. The retail code also clears the shared profiling bar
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

typedef struct ApeAnimAddOperatorNode {
    ApeAnimTreeNode node;           /* 0x00 */
    ApeTArray weights;              /* 0x28 */
} ApeAnimAddOperatorNode;

typedef struct ApeAnimAdditiveInOutNode {
    ApeAnimAddOperatorNode add;     /* 0x00 */
    float field_3C;                 /* 0x3C */
    float field_40;                 /* 0x40 */
    float field_44;                 /* 0x44 */
    float weight;                   /* 0x48 */
} ApeAnimAdditiveInOutNode;

typedef struct ApeAnimDef {
    char pad_00[8];
    float duration;                 /* 0x08 */
} ApeAnimDef;

typedef struct ApeAnimPlayAnimNode {
    int field_00;                   /* 0x00 */
    ApeAnimTreeNode node;           /* 0x04 */
    char pad_2C[0x10];
    int endState;                   /* 0x3C */
} ApeAnimPlayAnimNode;

extern const VMethod _vt$15ApeAnimTreeNode[];
extern const VMethod _vt$22ApeAnimAddOperatorNode[];
extern const VMethod _vt$24ApeAnimAdditiveInOutNode[];

/* the profiling bar shared by all tree nodes */
extern void *_15ApeAnimTreeNode$s_profileBar;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

extern void Add__24ApeAnimAdditiveInOutNodeP15ApeAnimTreeNodeT1fff(ApeAnimAdditiveInOutNode *self, ApeAnimTreeNode *base,
                                                                  ApeAnimTreeNode *added, float duration, float fadeIn, float fadeOut);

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

extern ApeAnimPlayAnimNode *CreateAnimNode__17ApeAnimCompositor(ApeAnimCompositor *self);
extern void SetAnimDef__19ApeAnimPlayAnimNodeP10ApeAnimDef(ApeAnimPlayAnimNode *self, ApeAnimDef *anim);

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

static __inline__ ApeAnimTreeNode *PlayTreeNode(ApeAnimPlayAnimNode *self)
{
    return self != 0 ? &self->node : 0;
}

static __inline__ void SetEndState(ApeAnimPlayAnimNode *self, int endState)
{
    self->endState = endState;
}

static __inline__ ApeAnimAddOperatorNode *CreateAddOperatorNode(ApeAnimAddOperatorNode *self)
{
    CreateTreeNode(&self->node);
    self->node.vtable = _vt$22ApeAnimAddOperatorNode;
    CreateArray(&self->weights, 2);
    return self;
}

static __inline__ ApeAnimAdditiveInOutNode *CreateAdditiveInOutNode(ApeAnimAdditiveInOutNode *self)
{
    CreateAddOperatorNode(&self->add);
    self->add.node.vtable = _vt$24ApeAnimAdditiveInOutNode;
    self->field_3C = 0.0f;
    self->field_40 = 0.0f;
    self->field_44 = 0.0f;
    self->weight = 1.0f;
    return self;
}

static __inline__ void *NewObject(unsigned int size)
{
    return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
}

static __inline__ ApeAnimAdditiveInOutNode *NewNode(ApeAnimTreeNode *source)
{
    ApeAnimAdditiveInOutNode *node = CreateAdditiveInOutNode(NewObject(sizeof(ApeAnimAdditiveInOutNode)));

    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(&node->add.node, source);
    return node;
}

ApeAnimTreeNode *PlayAnimAdditive__17ApeAnimCompositorUiP10ApeAnimDefT2fffQ219ApeAnimPlayAnimNode8EndState(ApeAnimCompositor *self, unsigned int label, ApeAnimDef *base, ApeAnimDef *anim, float fadeIn, float duration, float fadeOut, int endState)
{
    ApeAnimTreeNode *current;
    ApeAnimTreeNode *parent;
    ApeAnimAdditiveInOutNode *additive;
    ApeAnimPlayAnimNode *play;

    if (anim == 0) {
        return 0;
    }
    ProfileBegin();
    current = FindNode(self, label);
    if (current == 0) {
        ProfileEnd();
        return 0;
    }
    parent = current->parent;
    additive = NewNode(parent);
    play = CreateAnimNode__17ApeAnimCompositor(self);
    SetEndState(play, endState);
    AddChild(parent, &additive->add.node);
    if (duration == 0.0f) {
        duration = anim->duration;
    }
    Add__24ApeAnimAdditiveInOutNodeP15ApeAnimTreeNodeT1fff(additive, current, PlayTreeNode(play), duration, fadeIn, fadeOut);
    AddLabel(self, label, &additive->add.node);
    RemoveChild(parent, current, 0);
    SetAnimDef__19ApeAnimPlayAnimNodeP10ApeAnimDef(play, anim);
    ProfileEnd();
    return PlayTreeNode(play);
}
