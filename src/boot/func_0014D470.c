/* func_0014D470 -- 164 bytes.
 *
 * A function of the boot executable at 0x0014D470; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the object pointer with func_00152570 and calls virtual method 36 of
 * the object with the five arguments of the caller. Returns the error code of
 * the check when it fails, 55 when the field at 0x10C of the object is
 * neither 0 nor 7, otherwise the result of the method.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int, int, int, int, int);
} Method;
typedef struct System {
    char pad_000[0x10C];
    int state; /* 0x10C */
    char pad_110[0x20];
    Method *methods; /* 0x130 */
} System;
extern int func_00152570(System *handle, System **out);

int func_0014D470(System *handle, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    System *system;
    int result = func_00152570(handle, &system);
    if (result) return result;
    if (system->state != 0 && system->state != 7) return 55;
    return system->methods[36].call((char *)system + system->methods[36].delta,
        arg1, arg2, arg3, arg4, arg5);
}
