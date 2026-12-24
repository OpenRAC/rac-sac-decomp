/* func_00139B50 -- 60 bytes.
 *
 * A function of the boot executable at 0x00139B50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * argument to func_001590B0. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_001590B0(void *object, unsigned int outputHandle);

int func_00139B50(void *handle, unsigned int outputHandle)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_001590B0(object, outputHandle);
}
