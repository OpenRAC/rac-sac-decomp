/* FE.REL 0x0E7A98, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0E7AB2 (224 bytes linked using the measured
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
    float field_34;
    int field_38;
    int field_3c;
    int field_40;
    struct AnimArray array_44;
    signed char field_58;
    signed char field_59;
};

extern unsigned char D_FE_10EB60[];
extern unsigned char D_FE_10EAD0[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(
    struct AnimArray *array, unsigned int capacity, struct ApeAllocator *allocator, int clear);

struct AnimNode *__19ApeAnimPlayAnimNode(struct AnimNode *node)
{
    struct AnimArray *array_10;
    struct AnimArray *array_44;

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
    array_44 = &node->array_44;
    node->vtable = D_FE_10EAD0;
    node->field_34 = 1.0f;
    node->field_2c = 0;
    node->field_30 = 0;
    node->field_38 = 0;
    node->field_3c = 0;
    node->field_40 = 0;
    node->array_44.items = 0;
    array_44->element_size = 4;
    array_44->count = 0;
    array_44->capacity = 0;
    array_44->flags = 0;
    array_44->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_44, 0, 0, 0);
    node->field_58 = 0;
    node->field_59 = 0;
    return node;
}
