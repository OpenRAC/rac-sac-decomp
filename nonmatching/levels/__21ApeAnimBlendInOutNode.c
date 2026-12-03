/* FE.REL 0x0E88D8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0E88E8 (216 bytes linked using the measured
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
    struct AnimArray array_2c;
    signed char field_40;
    unsigned char reserved_41[0x7];
    int field_48;
    int field_4c;
    signed char field_50;
};

extern unsigned char D_FE_10EB60[];
extern unsigned char D_FE_10E888[];
extern unsigned char D_FE_10E7F8[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(
    struct AnimArray *array, unsigned int capacity, struct ApeAllocator *allocator, int clear);

struct AnimNode *__21ApeAnimBlendInOutNode(struct AnimNode *node)
{
    struct AnimArray *array_10;
    struct AnimArray *array_2c;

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
    array_2c = &node->array_2c;
    node->vtable = D_FE_10E888;
    node->array_2c.items = 0;
    array_2c->element_size = 4;
    array_2c->count = 0;
    array_2c->capacity = 0;
    array_2c->flags = 0;
    array_2c->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_2c, 2, 0, 0);
    node->field_40 = 0;
    node->vtable = D_FE_10E7F8;
    node->field_40 = 1;
    node->field_50 = 0;
    node->field_48 = 0;
    node->field_4c = 0;
    return node;
}
