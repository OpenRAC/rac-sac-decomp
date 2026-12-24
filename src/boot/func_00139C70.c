/* func_00139C70 -- 92 bytes.
 *
 * A function of the boot executable at 0x00139C70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * arguments to func_00159258. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_00159258(void *object, int channelCount, unsigned int flags, void *extra);

int func_00139C70(void *handle, int channelCount, unsigned int flags, void *extra)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_00159258(object, channelCount, flags, extra);
}
