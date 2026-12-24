/* func_0014D518 -- 156 bytes.
 *
 * A function of the boot executable at 0x0014D518; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a system object from its handle and calls its virtual method 37
 * with the four arguments of the caller, followed by the constants -1 and 1.
 * Returns the error code of the lookup when it fails, 55 when the field at
 * 0x10C of the object is neither 0 nor 7, otherwise the result of the method.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int, int, int, int, int, int);
} Method;
typedef struct System {
    char pad_000[0x10C];
    int state; /* 0x10C */
    char pad_110[0x20];
    Method *methods; /* 0x130 */
} System;
extern int func_00152570(System *handle, System **out);

int func_0014D518(System *handle, int arg1, int arg2, int arg3, int arg4)
{
    System *system;
    int result = func_00152570(handle, &system);
    if (result) return result;
    if (system->state != 0 && system->state != 7) return 55;
    return system->methods[37].call((char *)system + system->methods[37].delta,
        arg1, arg2, arg3, arg4, -1, 1);
}
