/* func_0013A9F0 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013A9F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; otherwise the object is passed on to
 * func_0015C698 with the two remaining arguments, and its
 * result is returned.
 * func_0015C698 only tests the first of the two; the retail code passes
 * both all the same.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C698(void *object, int arg1, int arg2);

int func_0013A9F0(void *handle, int arg1, int arg2)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0015C698(object, arg1, arg2);
}
