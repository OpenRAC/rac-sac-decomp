/* func_00136D48 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136D48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013C8E0 with the handle and a flag reduced to 0 or 1, and
 * returns its result. A null handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C8E0(void *handle, int flag);

int func_00136D48(void *handle, int flag)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013C8E0(handle, flag != 0);
}
