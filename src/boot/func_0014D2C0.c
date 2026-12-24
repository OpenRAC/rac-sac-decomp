/* func_0014D2C0 -- 100 bytes.
 *
 * A function of the boot executable at 0x0014D2C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the object pointer with func_00152570 and calls virtual method 32 of
 * the object with the argument of the caller. Returns the error code of the
 * check when it fails, 55 when the field at 0x10C of the object is neither 0
 * nor 7, otherwise the result of the method.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int);
} Method;
typedef struct System {
    char pad_000[0x10C];
    int state; /* 0x10C */
    char pad_110[0x20];
    Method *methods; /* 0x130 */
} System;
extern int func_00152570(System *handle, System **out);

int func_0014D2C0(System *handle, int arg1)
{
    System *system;
    int result = func_00152570(handle, &system);
    if (result) return result;
    if (system->state != 0 && system->state != 7) return 55;
    return system->methods[32].call((char *)system + system->methods[32].delta,
        arg1);
}
