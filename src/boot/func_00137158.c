/* func_00137158 -- 44 bytes.
 *
 * A function of the boot executable at 0x00137158; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013CE90 with the same arguments and returns its result. A null
 * handle gives the error code 37.
 */

#define ERROR_INVALID_PARAM 37

extern int func_0013CE90(void *handle, int a1, int a2, int a3, int a4);

int func_00137158(void *handle, int a1, int a2, int a3, int a4)
{
    if (!handle) {
        return ERROR_INVALID_PARAM;
    }
    return func_0013CE90(handle, a1, a2, a3, a4);
}
