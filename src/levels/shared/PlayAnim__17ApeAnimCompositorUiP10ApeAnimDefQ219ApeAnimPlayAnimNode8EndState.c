/* PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an animation under a label, in place of the node that holds the label
 * now. Returns the tree node of the animation, or null without an animation.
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

struct ApeAnimDef;

typedef struct ApeAnimPlayAnimNode {
    int field_00;                   /* 0x00 */
    ApeAnimTreeNode node;           /* 0x04 */
    char pad_2C[0x10];
    int endState;                   /* 0x3C */
} ApeAnimPlayAnimNode;

/* The profiling bar shared by all tree nodes. */
typedef struct ProfileBarHolder {
    void *bar;
} ProfileBarHolder;

extern ProfileBarHolder _15ApeAnimTreeNode$s_profileBar;

extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(LabelMap *map, const unsigned int *key,
                                                                 int *index);
extern void Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(LabelMap *map,
                                                                           const unsigned int *key,
                                                                           ApeAnimTreeNode *node);
extern void RemoveLabel__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int label);
extern int Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(ApeTArray *self,
                                                                       ApeAnimTreeNode *const *value);
extern ApeAnimPlayAnimNode *CreateAnimNode__17ApeAnimCompositor(ApeAnimCompositor *self);
extern void SetAnimDef__19ApeAnimPlayAnimNodeP10ApeAnimDef(ApeAnimPlayAnimNode *self, struct ApeAnimDef *anim);

/* The object pointer adjusted for virtual method n. */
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

static __inline__ void RemoveChild(ApeAnimTreeNode *self, ApeAnimTreeNode *child, int destroy)
{
    self->vtable[5].func(VTHIS(self, 5), child, destroy);
}

static __inline__ void AddChild(ApeAnimTreeNode *self, ApeAnimTreeNode *child)
{
    Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(&self->children, &child);
    if (child != 0)
        child->parent = self;
}

/* The tree node inside a play node; no play node has no tree node. */
static __inline__ ApeAnimTreeNode *PlayTreeNode(ApeAnimPlayAnimNode *self)
{
    return self != 0 ? &self->node : 0;
}

static __inline__ void SetEndState(ApeAnimPlayAnimNode *self, int endState)
{
    self->endState = endState;
}

ApeAnimTreeNode *PlayAnim__17ApeAnimCompositorUiP10ApeAnimDefQ219ApeAnimPlayAnimNode8EndState(
    ApeAnimCompositor *self, unsigned int label, struct ApeAnimDef *anim, int endState)
{
    ApeAnimPlayAnimNode *play;
    ApeAnimTreeNode *current;

    if (anim == 0)
        return 0;
    play = CreateAnimNode__17ApeAnimCompositor(self);
    ProfileBegin();
    current = FindNode(self, label);
    SetEndState(play, endState);
    if (current == 0) {
        AddChild(&self->node, PlayTreeNode(play));
        AddLabel(self, label, PlayTreeNode(play));
    } else {
        ApeAnimTreeNode *parent = current->parent;

        AddChild(parent, PlayTreeNode(play));
        AddLabel(self, label, PlayTreeNode(play));
        RemoveChild(parent, current, 1);
    }
    SetAnimDef__19ApeAnimPlayAnimNodeP10ApeAnimDef(play, anim);
    ProfileEnd();
    return PlayTreeNode(play);
}
