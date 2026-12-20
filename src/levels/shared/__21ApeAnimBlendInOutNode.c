/* __21ApeAnimBlendInOutNode -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the blend in/out node: sets the vtable chain, and
 * initialises its two arrays (the second with capacity 2) and the flag bytes.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__24ApeAnimMergeOperatorNode.c.
 */

struct AnimArray {
    void *items;                /* 0x0 */
    unsigned short count;       /* 0x4 */
    unsigned short capacity;    /* 0x6 */
    unsigned int flags;         /* 0x8 */
    unsigned short element_size;/* 0xC */
    unsigned short pad_0e;      /* 0xE */
    void *allocator;            /* 0x10 */
};

/* View of the node starting at offset 0x04. */
struct BlendInOutSub {
    int pad_00;                     /* 0x04 (sub + 0x00) */
    int field_4;                    /* 0x08 (sub + 0x04) */
    int field_8;                    /* 0x0C (sub + 0x08) */
    char pad_0c[0x14];              /* 0x10..0x23 (sub + 0x0C) */
    int field_20;                   /* 0x24 (sub + 0x20) */
    unsigned char *vtable;          /* 0x28 (sub + 0x24) */
    char pad_28[0x14];             /* 0x2C..0x3F (sub + 0x28) */
    unsigned char field_3c;         /* 0x40 (sub + 0x3C) */
};

struct BlendInOutNode {
    char pad_00[4];                 /* 0x00 */
    int field_4;                    /* 0x04 */
    char pad_08[8];                 /* 0x08..0x0F */
    struct AnimArray array_10;      /* 0x10 */
    int field_24;                   /* 0x24 */
    unsigned char *vtable;          /* 0x28 */
    struct AnimArray array_2c;      /* 0x2C */
    unsigned char field_40;         /* 0x40 */
    char pad_41[7];                 /* 0x41 */
    int field_48;                   /* 0x48 */
    int field_4c;                   /* 0x4C */
    unsigned char field_50;         /* 0x50 */
};

extern unsigned char _vt$15ApeAnimTreeNode[];
extern unsigned char _vt$24ApeAnimMergeOperatorNode[];
extern unsigned char _vt$21ApeAnimBlendInOutNode[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(struct AnimArray *array, unsigned int capacity, void *allocator, int clear);

struct BlendInOutNode *__21ApeAnimBlendInOutNode(struct BlendInOutNode *self)
{
    struct BlendInOutSub *sub;
    struct AnimArray *arr;

    sub = (struct BlendInOutSub *)&self->field_4;
    sub->vtable = _vt$15ApeAnimTreeNode;
    self->field_4 = 0;
    sub->field_4 = 0;
    sub->field_8 = 0;
    arr = &self->array_10;
    arr->items = 0;
    arr->element_size = 4;
    arr->count = 0;
    arr->capacity = 0;
    arr->flags = 0;
    arr->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(arr, 0, 0, 0);
    sub->field_20 = 0;
    sub->vtable = _vt$24ApeAnimMergeOperatorNode;
    arr = &self->array_2c;
    arr->items = 0;
    arr->element_size = 4;
    arr->count = 0;
    arr->capacity = 0;
    arr->flags = 0;
    arr->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(arr, 2, 0, 0);
    sub->field_3c = 0;
    self->vtable = _vt$21ApeAnimBlendInOutNode;
    self->field_40 = 1;
    self->field_50 = 0;
    self->field_48 = 0;
    self->field_4c = 0;
    return self;
}
