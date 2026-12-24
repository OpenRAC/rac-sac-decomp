/* func_00133518 -- 28 bytes.
 *
 * A function of the boot executable at 0x00133518; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes a handle on to func_00139168 and returns its result.
 */

extern int func_00139168(void *handle);

int func_00133518(void *handle)
{
    return func_00139168(handle);
}
