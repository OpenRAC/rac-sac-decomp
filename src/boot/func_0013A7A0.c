/* func_0013A7A0 -- 108 bytes.
 *
 * A function of the boot executable at 0x0013A7A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; otherwise the object is passed on to
 * func_0015C418 with the four remaining arguments, and its
 * result is returned.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C418(void *object, int index, void *sound, int paused, unsigned int *out);

int func_0013A7A0(void *handle, int index, void *sound, int paused, unsigned int *out)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0015C418(object, index, sound, paused, out);
}
