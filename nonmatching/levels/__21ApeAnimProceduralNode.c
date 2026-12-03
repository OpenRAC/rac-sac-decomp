/* FE.REL 0x0E8340, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0E8350 (240 bytes linked using the measured
 * retail data targets). Recover the constructor or destructor ordering from
 * the class's other methods.
 */

struct ApeAllocator;

struct AnimArray {
    void *items;
    unsigned short count;
    unsigned short capacity;
    unsigned int flags;
    unsigned short element_size;
    struct ApeAllocator *allocator;
};

struct AnimNode {
    unsigned char reserved_0[0x4];
    int field_4;
    int field_8;
    int field_c;
    struct AnimArray array_10;
    int field_24;
    unsigned char *vtable;
    int field_2c;
    int field_30;
    struct AnimArray array_34;
    struct AnimArray array_48;
};

extern unsigned char D_FE_10EB60[];
extern unsigned char D_FE_10E918[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(
    struct AnimArray *array, unsigned int capacity, struct ApeAllocator *allocator, int clear);

struct AnimNode *__21ApeAnimProceduralNode(struct AnimNode *node)
{
    struct AnimArray *array_10;
    struct AnimArray *array_34;
    struct AnimArray *array_48;

    array_10 = &node->array_10;
    node->vtable = D_FE_10EB60;
    node->field_4 = 0;
    node->field_8 = 0;
    node->field_c = 0;
    node->array_10.items = 0;
    array_10->element_size = 4;
    array_10->count = 0;
    array_10->capacity = 0;
    array_10->flags = 0;
    array_10->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_10, 0, 0, 0);
    node->field_24 = 0;
    array_34 = &node->array_34;
    node->vtable = D_FE_10E918;
    node->field_2c = 0;
    node->field_30 = 0;
    node->array_34.items = 0;
    array_34->element_size = 4;
    array_34->count = 0;
    array_34->capacity = 0;
    array_34->flags = 0;
    array_34->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_34, 0, 0, 0);
    array_48 = &node->array_48;
    node->array_48.items = 0;
    array_48->element_size = 4;
    array_48->count = 0;
    array_48->capacity = 0;
    array_48->flags = 0;
    array_48->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_48, 0, 0, 0);
    return node;
}
