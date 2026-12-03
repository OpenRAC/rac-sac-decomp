struct ApeArray {
    float *items;
    unsigned short count;
    unsigned short capacity;
};

extern void Grow__12ApeArrayBaseUi(struct ApeArray *array, unsigned int capacity);

int Append__t9ApeTArray1ZfRCf(struct ApeArray *array, const float *value)
{
    if (array->count == array->capacity)
        Grow__12ApeArrayBaseUi(array, 2 * array->capacity);

    array->items[array->count] = *value;
    ++array->count;
    return array->count - 1;
}
