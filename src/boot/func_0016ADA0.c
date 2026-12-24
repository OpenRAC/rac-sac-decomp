/* func_0016ADA0 -- 140 bytes.
 *
 * A function of the boot executable at 0x0016ADA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the memory used by an output object to a table of totals: 256 to entry
 * 4 and, when it has channels, 80 for each channel of its group to entry 5.
 * Ends with func_00174DD8 for the common part and returns its result, or the
 * error of func_00160EE8.
 */

typedef struct Group Group;

typedef struct Output {
    char pad_00[0x28];
    Group *group;           /* 0x28 */
    char pad_2C[0xD0];
    void *channels;         /* 0xFC */
} Output;

extern void func_001494C8(int *values, int index, int delta);
extern int func_00160EE8(Group *group, int *count);
extern int func_00174DD8(Output *self, int *values);

int func_0016ADA0(Output *self, int *values)
{
    func_001494C8(values, 4, 256);
    if (self->channels) {
        int count = 0;

        if (self->group) {
            int result = func_00160EE8(self->group, &count);
            if (result) return result;
        }
        func_001494C8(values, 5, count * 80);
    }
    return func_00174DD8(self, values);
}
