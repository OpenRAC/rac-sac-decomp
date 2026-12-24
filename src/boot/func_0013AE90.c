/* func_0013AE90 -- 108 bytes.
 *
 * A function of the boot executable at 0x0013AE90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up an object from its handle with func_0015B460. When that succeeds
 * (returns 0), the object is handed to func_0015C738 with the remaining
 * arguments. Returns the status of the last call made.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C738(void *object, void *arg1, void *arg2, int *arg3, int *arg4);

int func_0013AE90(void *handle, void *arg1, void *arg2, int *arg3, int *arg4)
{
    void *object;
    int status = func_0015B460(handle, &object);

    if (status == 0) {
        status = func_0015C738(object, arg1, arg2, arg3, arg4);
    }
    return status;
}
