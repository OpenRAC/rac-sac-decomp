/* func_0014DAB0 -- 76 bytes.
 *
 * A function of the boot executable at 0x0014DAB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a system object from its handle and calls its virtual method 49
 * with the argument of the caller. Returns the error code of the lookup when
 * it fails, otherwise the result of the method.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int);
} Method;
typedef struct System {
    char pad_000[0x130];
    Method *methods; /* 0x130 */
} System;
extern int func_00152570(System *handle, System **out);

int func_0014DAB0(System *handle, int arg1)
{
    System *system;
    int result = func_00152570(handle, &system);
    if (result) return result;
    return system->methods[49].call((char *)system + system->methods[49].delta,
        arg1);
}
