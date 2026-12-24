/* func_00174CE8 -- 132 bytes.
 *
 * A function of the boot executable at 0x00174CE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates channels from one of the two groups of the output: the one at 0x38
 * when bit 0x10 of the mode is set, or else the one at 0x28. Returns 0, 37 without
 * an output array, 10 when the group does not exist, or the error of the group.
 * The fifth argument is not used. The original tests the result in each branch,
 * although it could return it directly.
 */

typedef struct Channel Channel;
typedef struct Group Group;

typedef struct Output {
    char pad_00[0x28];
    Group *group;           /* 0x28 */
    int unk_2C[3];
    Group *otherGroup;      /* 0x38 */
} Output;

extern int func_00160AA8(Group *group, Channel **out, int index, int count, int *foundCount, int all);

int func_00174CE8(Output *self, int mode, Channel **out, int count, int unused, int *foundCount, int all)
{
    int result;

    if (!out) return 37;
    if (mode & 0x10) {
        if (!self->otherGroup) return 10;
        result = func_00160AA8(self->otherGroup, out, -1, count, foundCount, all);
        if (result) return result;
    } else {
        if (!self->group) return 10;
        result = func_00160AA8(self->group, out, -1, count, foundCount, all);
        if (result) return result;
    }
    return 0;
}
