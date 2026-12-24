/* func_0014D160 -- 108 bytes.
 *
 * A function of the boot executable at 0x0014D160; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the object pointer with func_00152570 and calls virtual method 29 of
 * the object with the three arguments of the caller. Returns the error code
 * of the check when it fails, otherwise the result of the method. The field
 * at 0x10C is not checked here.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int, int, int);
} Method;
typedef struct System {
    char pad_000[0x130];
    Method *methods; /* 0x130 */
} System;
extern int func_00152570(System *handle, System **out);

int func_0014D160(System *handle, int arg1, int arg2, int arg3)
{
    System *system;
    int result = func_00152570(handle, &system);
    if (result) return result;
    return system->methods[29].call((char *)system + system->methods[29].delta,
        arg1, arg2, arg3);
}
