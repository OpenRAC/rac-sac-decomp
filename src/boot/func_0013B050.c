/* func_0013B050 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013B050; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up an object from its handle with func_0015B460. When that succeeds
 * (returns 0), the object is handed to func_0015C800 with the remaining
 * argument. Returns the status of the last call made.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C800(void *object, int *result);

int func_0013B050(void *handle, int *result)
{
    void *object;
    int status = func_0015B460(handle, &object);

    if (status == 0) {
        status = func_0015C800(object, result);
    }
    return status;
}
