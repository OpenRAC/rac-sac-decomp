/* func_0013A920 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013A920; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; otherwise the object is passed on to
 * func_0015C650 with the remaining argument, and its
 * result is returned.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C650(void *object, unsigned int *settings);

int func_0013A920(void *handle, unsigned int *settings)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0015C650(object, settings);
}
