/* func_0016C270 -- 68 bytes.
 *
 * A function of the boot executable at 0x0016C270; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object that contains the given base part at 0x1C, a null pointer
 * staying null, and calls func_0016B2B0 with it and the other arguments. The
 * seventh argument is not passed on.
 */

typedef struct {
    char pad_00[0x1C];
    int base;          /* 0x1C */
} Object;

extern int func_0016B2B0(Object *self, int arg1, unsigned int arg2, int *arg3,
                         int arg4, int *arg5, int arg7, int arg8, int arg9,
                         int arg10, void *arg11);

static __inline__ Object *FromBase(int *base)
{
    return base ? (Object *)((char *)base - 0x1C) : 0;
}

int func_0016C270(int *base, int arg1, unsigned int arg2, int *arg3, int arg4,
                  int *arg5, int arg6, int arg7, int arg8, int arg9, int arg10,
                  void *arg11)
{
    return func_0016B2B0(FromBase(base), arg1, arg2, arg3, arg4, arg5, arg7,
                         arg8, arg9, arg10, arg11);
}
