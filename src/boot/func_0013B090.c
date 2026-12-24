/* func_0013B090 -- 108 bytes.
 *
 * A function of the boot executable at 0x0013B090; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up an object from its handle with func_0015B460. When that succeeds
 * (returns 0), the object is handed to func_0015C948 with the remaining
 * arguments. Returns the status of the last call made.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C948(void *object, unsigned int arg1, unsigned int arg2, int *total, void *details);

int func_0013B090(void *handle, unsigned int arg1, unsigned int arg2, int *total, void *details)
{
    void *object;
    int status = func_0015B460(handle, &object);

    if (status == 0) {
        status = func_0015C948(object, arg1, arg2, total, details);
    }
    return status;
}
