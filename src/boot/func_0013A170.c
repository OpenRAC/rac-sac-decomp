/* func_0013A170 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013A170; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes it with the
 * argument to func_0015BF90. Returns the error code when the handle is not
 * valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BF90(void *object, int *out);

int func_0013A170(void *handle, int *out)
{
    void *object;
    int result = func_0015B460(handle, &object);

    if (result) return result;
    return func_0015BF90(object, out);
}
