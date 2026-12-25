/* func_00174DD8 -- 252 bytes.
 *
 * A function of the boot executable at 0x00174DD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the memory of the two channel groups of an output in a table of totals,
 * each group once: a group is marked when it has been counted. Without a table
 * the marks are cleared. The second group is skipped when it is the first one.
 * Returns 0, or the error of func_00160FF0.
 */

typedef struct Group {
    int counted;            /* 0x00 */
} Group;

typedef struct Output {
    char pad_00[0x28];
    Group *group;           /* 0x28 */
    int unk_2C[3];
    Group *otherGroup;      /* 0x38 */
} Output;

extern int func_00160FF0(Group *self, void *tracker);

static __inline__ int CountGroup(Group *self, int *values)
{
    int result;

    if (values) {
        if (!self->counted) {
            result = func_00160FF0(self, values);
            if (result) return result;
            self->counted = 1;
        }
    } else {
        result = func_00160FF0(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}

int func_00174DD8(Output *self, int *values)
{
    if (self->group) {
        int result = CountGroup(self->group, values);
        if (result) return result;
    }
    if (self->otherGroup && self->otherGroup != self->group) {
        int result = CountGroup(self->otherGroup, values);
        if (result) return result;
    }
    return 0;
}
