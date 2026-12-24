/* func_0013AF40 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013AF40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up an object from its handle with func_0015B460. When that succeeds
 * (returns 0), the object is handed to func_0015C770 with the remaining
 * arguments. Returns the status of the last call made.
 * func_0015C770 takes no notice of what it is given and returns the
 * constant 79; the retail code passes the arguments all the same.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C770(void *object, int arg1, int arg2);

int func_0013AF40(void *handle, int arg1, int arg2)
{
    void *object;
    int status = func_0015B460(handle, &object);

    if (status == 0) {
        status = func_0015C770(object, arg1, arg2);
    }
    return status;
}
