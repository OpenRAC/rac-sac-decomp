/* __19ApeAnimPlayAnimNode -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the play-animation tree node: sets up two arrays and
 * the node's default vtable, time scale and percentage fields.
 * The retail code itself stores the vtable of the base class first and
 * overwrites it with the node's own.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__24ApeAnimMergeOperatorNode.c.
 */

struct ApeAllocator;

struct AnimArray {
    void *items;                    /* +0x00 */
    unsigned short count;           /* +0x04 */
    unsigned short capacity;        /* +0x06 */
    unsigned int flags;             /* +0x08 */
    unsigned short element_size;    /* +0x0C */
    struct ApeAllocator *allocator; /* +0x10 */
};

/* Base subobject that starts four bytes into the node. */
struct TreeBase {
    int field_00;                   /* node +0x04 */
    int field_04;                   /* node +0x08 */
    int field_08;                   /* node +0x0C */
    char pad_0C[0x14];
    int field_20;                   /* node +0x24 */
    unsigned char *vtable;          /* node +0x28 */
};

struct PlayAnimNode {
    char pad_00[4];                 /* +0x00 */
    int field_04;                   /* +0x04 */
    int field_08;                   /* +0x08 */
    int field_0C;                   /* +0x0C */
    struct AnimArray array_10;      /* +0x10 */
    int field_24;                   /* +0x24 */
    unsigned char *vtable;          /* +0x28 */
    int field_2C;                   /* +0x2C */
    int field_30;                   /* +0x30 */
    float field_34;                 /* +0x34 */
    float field_38;                 /* +0x38 */
    int field_3C;                   /* +0x3C */
    int field_40;                   /* +0x40 */
    struct AnimArray array_44;      /* +0x44 */
    signed char field_58;           /* +0x58 */
    signed char field_59;           /* +0x59 */
};

extern unsigned char _vt$15ApeAnimTreeNode[];
extern unsigned char _vt$19ApeAnimPlayAnimNode[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(
    struct AnimArray *array, unsigned int capacity, struct ApeAllocator *allocator, int clear);

struct PlayAnimNode *__19ApeAnimPlayAnimNode(struct PlayAnimNode *self)
{
    struct TreeBase *base;
    struct AnimArray *array_10;
    struct AnimArray *array_44;
    unsigned short elem;

    base = (struct TreeBase *)&self->field_04;
    base->vtable = _vt$15ApeAnimTreeNode;
    elem = 4;
    self->field_04 = 0;
    base->field_04 = 0;
    base->field_08 = 0;
    self->array_10.items = 0;
    array_10 = &self->array_10;
    array_10->element_size = elem;
    array_10->count = 0;
    array_10->capacity = 0;
    array_10->flags = 0;
    array_10->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_10, 0, 0, 0);
    base->field_20 = 0;
    self->vtable = _vt$19ApeAnimPlayAnimNode;
    self->field_34 = 1.0f;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    array_44 = &self->array_44;
    self->array_44.items = 0;
    array_44->element_size = elem;
    array_44->count = 0;
    array_44->capacity = 0;
    array_44->flags = 0;
    array_44->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_44, 0, 0, 0);
    self->field_58 = 0;
    self->field_59 = 0;
    return self;
}
