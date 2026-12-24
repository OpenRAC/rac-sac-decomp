/* func_001358C0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001358C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the object and the arguments on to func_0014CD08 and returns
 * its result; without an object, returns 37.
 */

typedef struct System System;

extern int func_0014CD08(System *handle, int arg1, int arg2);

int func_001358C0(System *object, int arg1, int arg2)
{
    if (!object)
        return 37;
    return func_0014CD08(object, arg1, arg2);
}
