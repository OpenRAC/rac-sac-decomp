struct Moby;

struct ApeArray {
    struct Moby **items;
    unsigned short count;
    unsigned short capacity;
};

extern void Grow__12ApeArrayBaseUi(struct ApeArray *array, unsigned int capacity);

int Append__t9ApeTArray1ZP4MobyRCP4Moby(struct ApeArray *array, struct Moby *const *value)
{
    if (array->count == array->capacity)
        Grow__12ApeArrayBaseUi(array, 2 * array->capacity);

    array->items[array->count] = *value;
    ++array->count;
    return array->count - 1;
}
