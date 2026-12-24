/* func_0015B920 -- 252 bytes.
 *
 * A function of the boot executable at 0x0015B920; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the number of voices of the output of a system in up to three
 * places: the first kind, the second kind and the total. Once the system is
 * initialised the two pools of the output are asked and added, before that
 * the output is chosen and its three stored numbers are taken. Returns 0 or
 * an error code.
 */

typedef struct Output {
    char pad_00[0x28];
    void *pool_28;
    char pad_2C[0xC];
    void *pool_38;
    char pad_3C[8];
    int count_44;
    int count_48;
    int total;
} Output;
typedef struct System {
    char pad_000[0x10];
    int initialised;
    char pad_014[0x4DC];
    Output *output;
    int outputType;
} System;

extern int func_00157E68(System *self, int outputType);
extern int func_00160EE8(void *pool, int *count);

int func_0015B920(System *self, int *first, int *second, int *total)
{
    int result;
    int secondCount = 0;
    int firstCount = 0;
    int sum;

    if (self->initialised) {
        if (self->output) {
            if (self->output->pool_28) {
                result = func_00160EE8(self->output->pool_28, &firstCount);
                if (result) return result;
            }
            if (self->output->pool_38) {
                result = func_00160EE8(self->output->pool_38, &secondCount);
                if (result) return result;
            }
        }
        sum = secondCount + firstCount;
    } else {
        result = func_00157E68(self, self->outputType);
        if (result) return result;
        firstCount = self->output->count_44;
        secondCount = self->output->count_48;
        sum = self->output->total;
    }
    if (second) *second = secondCount;
    if (first) *first = firstCount;
    if (total) *total = sum;
    return 0;
}
