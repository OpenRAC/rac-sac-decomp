/* func_00139700 -- 124 bytes.
 *
 * A function of the boot executable at 0x00139700; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * arguments on to func_0015BAE8. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BAE8(void *object, void *open, void *close, void *read, void *seek, int blockSize);

int func_00139700(void *handle, void *open, void *close, void *read, void *seek, int blockSize)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_0015BAE8(object, open, close, read, seek, blockSize);
}
