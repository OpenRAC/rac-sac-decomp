/* func_0013A540 -- 108 bytes.
 *
 * A function of the boot executable at 0x0013A540; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; otherwise the object is passed on to
 * func_0015C160 with the four remaining arguments, and its
 * result is returned.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C160(void *object, const char *name, unsigned int mode, void *info, void **out);

int func_0013A540(void *handle, const char *name, unsigned int mode, void *info, void **out)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0015C160(object, name, mode, info, out);
}
