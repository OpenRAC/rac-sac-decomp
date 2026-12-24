/* func_0014C5F8 -- 64 bytes.
 *
 * A function of the boot executable at 0x0014C5F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the object pointer with func_00152570 and calls virtual entry 6 of
 * the object with 1. Returns the error of the check or the result of the
 * call.
 */

typedef struct {
    short delta;
    short index;
    int (*call)();
} Method;

typedef struct {
    char pad_000[0x10C];
    int state; /* 0x10C */
    char pad_110[0x20];
    Method *methods; /* 0x130 */
} System;

extern int func_00152570(System *handle, System **out);

int func_0014C5F8(System *handle)
{
    System *system;
    int result;

    result = func_00152570(handle, &system);
    if (result)
        return result;
    return system->methods[6].call((char *)system + system->methods[6].delta, 1);
}
