/* CreateAnimNode__17ApeAnimCompositor -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a node that plays one animation, resets it and gives it the
 * channel data of the compositor.
 */

typedef struct ApeTArray {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} ApeTArray;

/* Base part shared by every node of the animation tree. */
typedef struct ApeAnimTreeNode {
    void *parent;                   /* 0x00 */
    int flags;                      /* 0x04 */
    void *instance;                 /* 0x08 */
    ApeTArray children;             /* 0x0C */
    int activeChild;                /* 0x20 */
    const void *vtable;             /* 0x24 */
} ApeAnimTreeNode;

typedef struct ApeAnimPlayAnimNode {
    int field_00;                   /* 0x00 */
    ApeAnimTreeNode node;           /* 0x04 */
    void *anim;                     /* 0x2C */
    float time;                     /* 0x30 */
    float speed;                    /* 0x34 */
    int field_38;                   /* 0x38 */
    int endState;                   /* 0x3C */
    int field_40;                   /* 0x40 */
    ApeTArray callbacks;            /* 0x44 */
    unsigned char field_58;         /* 0x58 */
    unsigned char field_59;         /* 0x59 */
} ApeAnimPlayAnimNode;

extern const char _vt$15ApeAnimTreeNode[];
extern const char _vt$19ApeAnimPlayAnimNode[];
extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeTArray *self, unsigned int capacity,
                                                     void *allocator, int fixedSize);
extern void AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(ApeAnimTreeNode *self, ApeAnimTreeNode *source);

static __inline__ void CreateArray(ApeTArray *self)
{
    self->items = 0;
    self->itemSize = 4;
    self->count = 0;
    self->capacity = 0;
    self->allocator = 0;
    self->flags = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(self, 0, 0, 0);
}

static __inline__ void CreateTreeNode(ApeAnimTreeNode *self)
{
    self->vtable = _vt$15ApeAnimTreeNode;
    self->parent = 0;
    self->flags = 0;
    self->instance = 0;
    CreateArray(&self->children);
    self->activeChild = 0;
}

static __inline__ ApeAnimPlayAnimNode *Construct(ApeAnimPlayAnimNode *self)
{
    CreateTreeNode(&self->node);
    self->node.vtable = _vt$19ApeAnimPlayAnimNode;
    self->anim = 0;
    self->time = 0.0f;
    self->speed = 1.0f;
    self->field_38 = 0;
    self->endState = 0;
    self->field_40 = 0;
    CreateArray(&self->callbacks);
    self->field_58 = 0;
    self->field_59 = 0;
    return self;
}

ApeAnimPlayAnimNode *CreateAnimNode__17ApeAnimCompositor(ApeAnimTreeNode *self)
{
    ApeAnimPlayAnimNode *node = Construct(BucketAlloc__6ApeMemUi(sizeof(ApeAnimPlayAnimNode)));

    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(&node->node, self);
    return node;
}
