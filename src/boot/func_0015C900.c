/* func_0015C900 -- 36 bytes.
 *
 * A function of the boot executable at 0x0015C900; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the pointer in D_001B7E50 through result. Returns 37 without a
 * place for the result, otherwise 0.
 */

extern void *D_001B7E50;

int func_0015C900(void **result)
{
    if (!result) return 37;
    *result = D_001B7E50;
    return 0;
}
