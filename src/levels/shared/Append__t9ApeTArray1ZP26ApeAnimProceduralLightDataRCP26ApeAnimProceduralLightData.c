/* Append a pointer, growing the storage when the array is full. */

struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

extern void Grow__12ApeArrayBaseUi(struct ApeArray *self, unsigned int capacity);

int Append__t9ApeTArray1ZP26ApeAnimProceduralLightDataRCP26ApeAnimProceduralLightData(struct ApeArray *self,
                                                    void *const *value)
{
    if (self->count == self->capacity)
        Grow__12ApeArrayBaseUi(self, 2 * self->capacity);
    self->items[self->count] = *value;
    ++self->count;
    return self->count - 1;
}
