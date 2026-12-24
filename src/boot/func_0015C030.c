/* func_0015C030 -- 168 bytes.
 *
 * A function of the boot executable at 0x0015C030; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads a value from each of the two objects at offsets 0xE38 and 0x864 with
 * func_0015D220 and stores the first through second, the second through
 * third and the sum through total. The value for first is always 0. Each
 * destination may be null. Returns 0.
 */

typedef struct Timer {
    char pad_00[0x28];
} Timer;

typedef struct System {
    char pad_000[0x864];
    Timer field_864;
    char pad_88C[0x5AC];
    Timer field_E38;
} System;

extern int func_0015D220(Timer *self, float *value);

int func_0015C030(System *self, float *first, float *second, float *third, float *total)
{
    float value;
    float sum = 0.0f;

    if (first) *first = 0.0f;
    if (func_0015D220(&self->field_E38, &value) == 0) {
        sum += value;
        if (second) *second = value;
    }
    if (func_0015D220(&self->field_864, &value) == 0) {
        sum += value;
        if (third) *third = value;
    }
    if (total) *total = sum;
    return 0;
}
