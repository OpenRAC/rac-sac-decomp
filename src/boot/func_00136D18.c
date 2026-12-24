/* func_00136D18 -- 44 bytes.
 *
 * A function of the boot executable at 0x00136D18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013C890 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013C890(void *handle, float *out1, float *out2);

int func_00136D18(void *handle, float *out1, float *out2)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013C890(handle, out1, out2);
}
