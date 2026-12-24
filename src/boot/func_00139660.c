/* func_00139660 -- 76 bytes.
 *
 * A function of the boot executable at 0x00139660; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * arguments on to func_0015BA68. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BA68(void *object, unsigned int blockLength, int blockCount);

int func_00139660(void *handle, unsigned int blockLength, int blockCount)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_0015BA68(object, blockLength, blockCount);
}
