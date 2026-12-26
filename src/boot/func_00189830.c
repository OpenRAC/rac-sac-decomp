/* func_00189830 -- 52 bytes.
 *
 * A function of the boot executable at 0x00189830; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a string to an unsigned long integer in the given base: calls _strtoul_r
 * with the current library context.
 */

struct Context;
extern struct Context *D_001CF8E4;
extern unsigned long _strtoul_r(struct Context *context, const char *str, char **endptr, int base);

unsigned long func_00189830(const char *str, char **endptr, int base)
{
    return _strtoul_r(D_001CF8E4, str, endptr, base);
}
