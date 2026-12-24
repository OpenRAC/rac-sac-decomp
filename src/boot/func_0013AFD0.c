/* func_0013AFD0 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013AFD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up an object from its handle with func_0015B460. When that succeeds
 * (returns 0), the object is handed to func_0015C780 with the remaining
 * argument. Returns the status of the last call made.
 * func_0015C780 takes no notice of what it is given and returns the
 * constant 79; the retail code passes the arguments all the same.
 */

extern int func_0015B460(void *handle, void **object);
extern int func_0015C780(void *object, int arg1);

int func_0013AFD0(void *handle, int arg1)
{
    void *object;
    int status = func_0015B460(handle, &object);

    if (status == 0) {
        status = func_0015C780(object, arg1);
    }
    return status;
}
