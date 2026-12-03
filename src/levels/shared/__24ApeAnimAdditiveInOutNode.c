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
    int field_0;
    int field_4;
    int field_8;
    struct AnimArray array_c;
    int field_20;
    unsigned char *vtable;
    struct AnimArray array_28;
    int field_3c;
    int field_40;
    int field_44;
    float field_48;
};

extern unsigned char D_FE_10EB60[];
extern unsigned char D_FE_10E768[];
extern unsigned char D_FE_10E6D8[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(
    struct AnimArray *array, unsigned int capacity, struct ApeAllocator *allocator, int clear);

struct AnimNode *__24ApeAnimAdditiveInOutNode(struct AnimNode *node)
{
    struct AnimArray *array_c;
    struct AnimArray *array_28;

    array_c = &node->array_c;
    node->vtable = D_FE_10EB60;
    node->field_0 = 0;
    node->field_4 = 0;
    node->field_8 = 0;
    node->array_c.items = 0;
    array_c->element_size = 4;
    array_c->count = 0;
    array_c->capacity = 0;
    array_c->flags = 0;
    array_c->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_c, 0, 0, 0);
    array_28 = &node->array_28;
    node->field_20 = 0;
    node->vtable = D_FE_10E768;
    node->array_28.items = 0;
    array_28->element_size = 4;
    array_28->count = 0;
    array_28->capacity = 0;
    array_28->flags = 0;
    array_28->allocator = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(array_28, 2, 0, 0);
    node->vtable = D_FE_10E6D8;
    node->field_48 = 1.0f;
    node->field_3c = 0;
    node->field_40 = 0;
    node->field_44 = 0;
    return node;
}
