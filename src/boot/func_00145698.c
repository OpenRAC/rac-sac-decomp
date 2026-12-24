/* func_00145698 -- 64 bytes.
 *
 * A function of the boot executable at 0x00145698; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_00148778 and calls func_001489F0
 * on it with the given value and 0. Returns the result of the search when it
 * fails, otherwise that of the call.
 */

typedef struct Object Object;

extern int func_00148778(Object *handle, Object **out);
extern int func_001489F0(Object *self, int value, int a);

int func_00145698(Object *handle, int value)
{
    Object *object;
    int r = func_00148778(handle, &object);
    if (r) return r;
    return func_001489F0(object, value, 0);
}
