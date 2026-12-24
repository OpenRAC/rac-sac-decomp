/* func_0013A470 -- 92 bytes.
 *
 * A function of the boot executable at 0x0013A470; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; otherwise the object is passed on to
 * func_0015C158 with the three remaining arguments, and its
 * result is returned.
 * func_0015C158 takes no notice of what it is given and returns the
 * constant 50; the retail code passes the arguments all the same.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C158(void *object, int arg1, int arg2, int arg3);

int func_0013A470(void *handle, int arg1, int arg2, int arg3)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0015C158(object, arg1, arg2, arg3);
}
