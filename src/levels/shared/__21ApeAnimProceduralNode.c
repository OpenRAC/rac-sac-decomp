/* __21ApeAnimProceduralNode -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the procedural node: builds the tree node it derives from,
 * clears its time and duration and creates its two empty lists.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__21ApeAnimBlendInOutNode.c.
 */

typedef struct AnimArray {
    void *items;                /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short itemSize;             /* 0x0C */
    int flags;                  /* 0x10 */
} AnimArray;

/* The tree node, as seen from offset 0x04 of the object. */
typedef struct ApeAnimTreeNode {
    int field_00;               /* 0x00 */
    void *parent;               /* 0x04 */
    int field_08;               /* 0x08 */
    AnimArray children;         /* 0x0C */
    void *channels;             /* 0x20 */
    unsigned char *vtable;      /* 0x24 */
} ApeAnimTreeNode;

typedef struct ApeAnimProceduralNode {
    int field_00;               /* 0x00 */
    ApeAnimTreeNode node;       /* 0x04 */
    float time;                 /* 0x2C */
    float duration;             /* 0x30 */
    AnimArray data;             /* 0x34 */
    AnimArray lights;           /* 0x48 */
} ApeAnimProceduralNode;

extern unsigned char _vt$15ApeAnimTreeNode[];
extern unsigned char _vt$21ApeAnimProceduralNode[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(AnimArray *array, unsigned int capacity, void *allocator, int clear);

static __inline__ void ConstructArray(AnimArray *array)
{
    array->items = 0;
    array->itemSize = 4;
    array->count = 0;
    array->capacity = 0;
    array->allocator = 0;
    array->flags = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array, 0, 0, 0);
}

static __inline__ void ConstructTreeNode(ApeAnimTreeNode *node)
{
    node->vtable = _vt$15ApeAnimTreeNode;
    node->field_00 = 0;
    node->parent = 0;
    node->field_08 = 0;
    ConstructArray(&node->children);
    node->channels = 0;
}

ApeAnimProceduralNode *__21ApeAnimProceduralNode(ApeAnimProceduralNode *self)
{
    ConstructTreeNode(&self->node);
    self->node.vtable = _vt$21ApeAnimProceduralNode;
    self->time = 0.0f;
    self->duration = 0.0f;
    ConstructArray(&self->data);
    ConstructArray(&self->lights);
    return self;
}
