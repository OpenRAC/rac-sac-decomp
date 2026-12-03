/* Append a value, growing the storage when the array is full. */

struct ApeArray {
    unsigned int *items;
    unsigned short count;
    unsigned short capacity;
};

extern void Grow__12ApeArrayBaseUi(struct ApeArray *self, unsigned int capacity);

int Append__t9ApeTArray1ZUiRCUi(struct ApeArray *self,
                                                    const unsigned int *value)
{
    if (self->count == self->capacity)
        Grow__12ApeArrayBaseUi(self, 2 * self->capacity);
    self->items[self->count] = *value;
    ++self->count;
    return self->count - 1;
}
