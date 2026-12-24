/* func_00148750 -- 40 bytes.
 *
 * A function of the boot executable at 0x00148750; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the method in entry 3 of the object's method table with the seven
 * other arguments, which are only passed on, and returns its result.
 */

typedef struct Object Object;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int arg1, int arg2, int arg3, int arg4,
                int arg5, int arg6, int arg7);
} Method;
struct Object {
    char pad_00[0x18];
    Method *methods; /* 0x18 */
};

int func_00148750(Object *self, int arg1, int arg2, int arg3, int arg4,
                  int arg5, int arg6, int arg7)
{
    return self->methods[3].call((char *)self + self->methods[3].delta,
                                 arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
