/* func_0016C2B8 -- 36 bytes.
 *
 * A function of the boot executable at 0x0016C2B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object that contains the given base part at 0x1C, a null pointer
 * staying null, and calls func_0016B858 with it.
 */

typedef struct {
    char pad_00[0x1C];
    int base;          /* 0x1C */
} Object;

extern int func_0016B858(Object *self);

static __inline__ Object *FromBase(int *base)
{
    return base ? (Object *)((char *)base - 0x1C) : 0;
}

int func_0016C2B8(int *base)
{
    return func_0016B858(FromBase(base));
}
