/* __24ApeAnimJointModifierNode -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an animation node that turns one joint: no inputs yet and no rotation.
 */

typedef struct ApeTArray {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} ApeTArray;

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
    void *parent;                   /* 0x00 */
    int flags;                      /* 0x04 */
    void *instance;                 /* 0x08 */
    ApeTArray children;             /* 0x0C */
    int activeChild;                /* 0x20 */
    const void *vtable;             /* 0x24 */
    AQuat rotation;                 /* 0x30 */
    float offsetX;                  /* 0x40 */
    float offsetY;                  /* 0x44 */
    float offsetZ;                  /* 0x48 */
} ApeAnimJointModifierNode;

extern const char _vt$15ApeAnimTreeNode[];
extern const char _vt$24ApeAnimJointModifierNode[];
extern const AMtx _9AMtxConst$IDENTITY;

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeTArray *self, unsigned int capacity,
                                                     void *allocator, int fixedSize);

extern AQuat *__5AQuatRC4AMtx(AQuat *self, const AMtx *matrix);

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

static __inline__ void CreateTreeNode(ApeAnimJointModifierNode *self)
{
    self->vtable = _vt$15ApeAnimTreeNode;
    self->parent = 0;
    self->flags = 0;
    self->instance = 0;
    CreateArray(&self->children);
    self->activeChild = 0;
}

ApeAnimJointModifierNode *__24ApeAnimJointModifierNode(ApeAnimJointModifierNode *self)
{
    CreateTreeNode(self);
    self->vtable = _vt$24ApeAnimJointModifierNode;
    __5AQuatRC4AMtx(&self->rotation, &_9AMtxConst$IDENTITY);
    self->offsetX = 0.0f;
    self->offsetY = 0.0f;
    self->offsetZ = 0.0f;
    return self;
}
