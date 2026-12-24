/* func_0013AD50 -- 92 bytes.
 *
 * A function of the boot executable at 0x0013AD50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up an object from its handle with func_0015B460. When that succeeds
 * (returns 0), the object is handed to func_0015C718 with the remaining
 * arguments. Returns the status of the last call made.
 * func_0015C718 takes no notice of what it is given and returns the
 * constant 79; the retail code passes the arguments all the same.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C718(void *object, int arg1, int arg2, int arg3);

int func_0013AD50(void *handle, int arg1, int arg2, int arg3)
{
    void *object;
    int status = func_0015B460(handle, &object);

    if (status == 0) {
        status = func_0015C718(object, arg1, arg2, arg3);
    }
    return status;
}
