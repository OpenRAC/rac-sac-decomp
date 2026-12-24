/* func_0013A860 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013A860; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; otherwise the object is passed on to
 * func_0015C5A8 with the remaining argument, and its
 * result is returned.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C5A8(void *object, void **out);

int func_0013A860(void *handle, void **out)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0015C5A8(object, out);
}
