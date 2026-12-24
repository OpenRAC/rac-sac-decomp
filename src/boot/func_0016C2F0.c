/* func_0016C2F0 -- 36 bytes.
 *
 * A function of the boot executable at 0x0016C2F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object that contains the given base part at 0x1C, a null pointer
 * staying null, and calls func_0016BAE8 with it.
 */

typedef struct {
    char pad_00[0x1C];
    int base;          /* 0x1C */
} Object;

extern int func_0016BAE8(Object *self);

static __inline__ Object *FromBase(int *base)
{
    return base ? (Object *)((char *)base - 0x1C) : 0;
}

int func_0016C2F0(int *base)
{
    return func_0016BAE8(FromBase(base));
}
