/* func_L03_136960 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lowers a value of the object by the given amount, but not below zero.
 */

typedef struct Object {
    char pad_000[0x274];
    float field_274;            /* 0x274 */
} Object;

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

void func_L03_136960(Object *self, float amount)
{
    float value = self->field_274 - amount;
    float zero = 0.0f;

    self->field_274 = *Max(&value, &zero);
}
