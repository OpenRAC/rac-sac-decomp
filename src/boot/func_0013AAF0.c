/* func_0013AAF0 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013AAF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; otherwise the object is passed on to
 * func_0015C6E0 with the remaining argument, and its
 * result is returned.
 * func_0015C6E0 takes no notice of what it is given and returns the
 * constant 79; the retail code passes the arguments all the same.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C6E0(void *object, int arg1);

int func_0013AAF0(void *handle, int arg1)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0015C6E0(object, arg1);
}
