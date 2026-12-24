/* func_001394B8 -- 124 bytes.
 *
 * A function of the boot executable at 0x001394B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * arguments on to func_0015B690. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015B690(void *object, int rate, int format, int outputChannels, int inputChannels,
                         int resampleMethod);

int func_001394B8(void *handle, int rate, int format, int outputChannels, int inputChannels,
                  int resampleMethod)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_0015B690(object, rate, format, outputChannels, inputChannels, resampleMethod);
}
