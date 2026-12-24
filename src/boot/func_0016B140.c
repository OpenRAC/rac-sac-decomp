/* func_0016B140 -- 84 bytes.
 *
 * A function of the boot executable at 0x0016B140; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the size of the semaphore, when the object has one, to entry 4 of a
 * table of totals, then lets func_00174DD8 add the common part and returns its
 * result.
 */

typedef struct Output {
    char pad_000[0x22C];
    void *semaphore;        /* 0x22C */
} Output;

extern int D_001B7E60;
extern void func_001494C8(int *values, int index, int delta);
extern int func_00174DD8(Output *self, int *values);

int func_0016B140(Output *self, int *values)
{
    if (self->semaphore) func_001494C8(values, 4, D_001B7E60);
    return func_00174DD8(self, values);
}
