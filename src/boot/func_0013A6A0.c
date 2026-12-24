/* func_0013A6A0 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013A6A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; otherwise the object is passed on to
 * func_0015C328 with the two remaining arguments, and its
 * result is returned.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C328(void *object, const char *name, void **out);

int func_0013A6A0(void *handle, const char *name, void **out)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0015C328(object, name, out);
}
