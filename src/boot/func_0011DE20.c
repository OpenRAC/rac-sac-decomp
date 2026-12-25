/* func_0011DE20 -- 28 bytes.
 *
 * A function of the boot executable at 0x0011DE20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares the token stored in the word before a callback record with a given
 * token. Returns 0 when they are equal, otherwise the complement of the stored
 * token.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA7430.c.
 */

int func_0011DE20(void *state, int token)
{
    int current = ((int *)state)[-1];

    if (current != token)
        return ~current;
    return 0;
}
