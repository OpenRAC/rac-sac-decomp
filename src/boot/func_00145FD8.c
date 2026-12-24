/* func_00145FD8 -- 108 bytes.
 *
 * A function of the boot executable at 0x00145FD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise returns the result of func_00148B28 for the object and the
 * remaining arguments.
 */

typedef struct Object Object;
typedef struct Counters Counters;

extern int func_00148778(Object *handle, Object **out);
extern int func_00148B28(Object *self, unsigned int mask, unsigned int event_mask, int *total, Counters *out);

int func_00145FD8(Object *handle, unsigned int mask, unsigned int event_mask, int *total, Counters *out)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    return func_00148B28(object, mask, event_mask, total, out);
}
