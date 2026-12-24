/* func_00145F98 -- 60 bytes.
 *
 * A function of the boot executable at 0x00145F98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise returns the result of func_00148AD0 for the object and the
 * remaining argument.
 */

typedef struct Object Object;

extern int func_00148778(Object *handle, Object **out);
extern int func_00148AD0(Object *self, int *out);

int func_00145F98(Object *handle, int *out)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    return func_00148AD0(object, out);
}
