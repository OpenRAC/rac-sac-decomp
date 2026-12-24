/* func_0018dfa0 -- 12 bytes.
 *
 * A function of the boot executable at 0x0018DFA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Ignores its argument and returns the address of g_002052B0.
 */

struct _reent;

extern int g_002052B0;

int *func_0018DFA0(struct _reent *ptr)
{
    return &g_002052B0;
}
