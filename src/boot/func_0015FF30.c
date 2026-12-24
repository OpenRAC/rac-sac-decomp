/* func_0015FF30 -- 88 bytes.
 *
 * A function of the boot executable at 0x0015FF30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the heap and the second argument, a number of bytes to keep free, on to
 * func_0015E1D8 and returns its result. Returns 0 when func_0015D730 returns a
 * value other than 0.
 */

extern int func_0015D730(void);
extern int func_0015E1D8(void *heap, unsigned int pad);

int func_0015FF30(void *heap, unsigned int pad)
{
    int result = 0;

    if (!func_0015D730()) result = func_0015E1D8(heap, pad);
    return result;
}
