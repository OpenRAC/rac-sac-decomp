/* Remove an entry by moving the last entry into its slot. */

struct ApeArray {
    void **items;
    unsigned short count;
};

void Delete__t9ApeTArray1ZP26ApeAnimProceduralLightDatai(struct ApeArray *self, int index)
{
    --self->count;
    if (index != self->count)
        self->items[index] = self->items[self->count];
}
