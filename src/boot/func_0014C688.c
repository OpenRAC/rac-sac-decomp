/* func_0014C688 -- 180 bytes.
 *
 * A function of the boot executable at 0x0014C688; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the object pointer with func_00152570 and passes the arguments to
 * virtual entry 8 of the object when its state is 0 or 7, otherwise returns
 * 55. Returns the error of the check or the result of the call.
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

int func_0014C688(System *handle, int a, int b, int c, int d, int e, int f)
{
    System *system;
    int result;

    result = func_00152570(handle, &system);
    if (result)
        return result;
    if (system->state != 0 && system->state != 7)
        return 55;
    return system->methods[8].call((char *)system + system->methods[8].delta,
        a, b, c, d, e, f);
}
