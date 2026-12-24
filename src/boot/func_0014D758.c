/* func_0014D758 -- 100 bytes.
 *
 * A function of the boot executable at 0x0014D758; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a system object from its handle and calls its virtual method 42
 * with the argument of the caller. Returns the error code of the lookup when
 * it fails, 55 when the field at 0x10C of the object is neither 0 nor 7,
 * otherwise the result of the method.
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

int func_0014D758(System *handle, int arg1)
{
    System *system;
    int result = func_00152570(handle, &system);
    if (result) return result;
    if (system->state != 0 && system->state != 7) return 55;
    return system->methods[42].call((char *)system + system->methods[42].delta,
        arg1);
}
