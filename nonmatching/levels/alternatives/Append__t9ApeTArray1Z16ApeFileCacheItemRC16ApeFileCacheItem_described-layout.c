/* FE.REL 0x0E9D50, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0E9DA0 (280 bytes linked). Check the element
 * copy and growth ordering against a specialization of the same element
 * type.
 */

struct ApeFileCacheItem {
    char path[256];
    void *data;
    unsigned int size;
};

struct ApeArray {
    struct ApeFileCacheItem *items;
    unsigned short count;
    unsigned short capacity;
};

extern void Grow__12ApeArrayBaseUi(struct ApeArray *array, unsigned int capacity);

int Append__t9ApeTArray1Z16ApeFileCacheItemRC16ApeFileCacheItem(struct ApeArray *array, const struct ApeFileCacheItem *value)
{
    if (array->count == array->capacity)
        Grow__12ApeArrayBaseUi(array, 2 * array->capacity);

    array->items[array->count] = *value;
    ++array->count;
    return array->count - 1;
}
