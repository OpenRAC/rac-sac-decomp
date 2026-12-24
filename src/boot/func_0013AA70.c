/* func_0013AA70 -- 44 bytes.
 *
 * A function of the boot executable at 0x0013AA70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; otherwise the object is passed on to
 * func_0015C6B0 alone, and its
 * result is returned.
 * func_0015C6B0 takes no notice of the object and returns the constant 50.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C6B0(void *object);

int func_0013AA70(void *handle)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0015C6B0(object);
}
