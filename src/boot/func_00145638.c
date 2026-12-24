/* func_00145638 -- 92 bytes.
 *
 * A function of the boot executable at 0x00145638; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_00148778 and calls its method 8
 * with the given arguments. Returns the result of the search when it fails,
 * otherwise that of the method.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Object {
    char pad_00[0x18];
    Method *methods;
} Object;

extern int func_00148778(Object *handle, Object **out);

int func_00145638(Object *handle, int a, int b)
{
    Object *object;
    int r = func_00148778(handle, &object);
    if (r) return r;
    return object->methods[8].call((char *)object + object->methods[8].delta, a, b);
}
