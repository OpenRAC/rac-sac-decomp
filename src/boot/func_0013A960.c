/* func_0013A960 -- 36 bytes.
 *
 * A function of the boot executable at 0x0013A960; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the object of a handle. The error code of the lookup is
 * returned if there is one; when the lookup succeeds the result is the
 * fixed code 79. The second argument is ignored.
 */

extern int func_0015B460(void *handle, void **object);

int func_0013A960(void *handle, int arg1)
{
    void *object;
    int result;

    result = func_0015B460(handle, &object);
    if (result == 0) {
        result = 79;
    }
    return result;
}
