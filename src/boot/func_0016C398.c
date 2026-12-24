/* func_0016C398 -- 64 bytes.
 *
 * A function of the boot executable at 0x0016C398; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object that contains the given base part at 0x1C and returns three
 * of its values, at 0x124, 0x228 and 0x114, each through an optional pointer.
 * Returns 0.
 */

typedef struct {
    char pad_000[0x1C];
    int base;          /* 0x01C */
    char pad_020[0xF4];
    int unk_114;       /* 0x114 */
    char pad_118[0xC];
    int unk_124;       /* 0x124 */
    char pad_128[0x100];
    int unk_228;       /* 0x228 */
} Object;

static __inline__ Object *FromBase(int *base)
{
    return base ? (Object *)((char *)base - 0x1C) : 0;
}

int func_0016C398(int *base, int *out1, int *out2, int *out3)
{
    Object *self = FromBase(base);

    if (out1) *out1 = self->unk_124;
    if (out2) *out2 = self->unk_228;
    if (out3) *out3 = self->unk_114;
    return 0;
}
