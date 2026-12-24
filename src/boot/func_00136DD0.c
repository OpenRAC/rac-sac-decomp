/* func_00136DD0 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136DD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013C960 with the handle and a flag reduced to 0 or 1, and
 * returns its result. A null handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C960(void *handle, int flag);

int func_00136DD0(void *handle, int flag)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013C960(handle, flag != 0);
}
