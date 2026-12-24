/* func_0016C330 -- 36 bytes.
 *
 * A function of the boot executable at 0x0016C330; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object that contains the given base part at 0x1C, a null pointer
 * staying null, and calls func_0016BCE0 with it and the other
 * arguments.
 */

typedef struct {
    char pad_00[0x1C];
    int base;          /* 0x1C */
} Object;

extern int func_0016BCE0(Object *self, unsigned int mode, void *info,
                         void **result);

static __inline__ Object *FromBase(int *base)
{
    return base ? (Object *)((char *)base - 0x1C) : 0;
}

int func_0016C330(int *base, unsigned int mode, void *info, void **result)
{
    return func_0016BCE0(FromBase(base), mode, info, result);
}
