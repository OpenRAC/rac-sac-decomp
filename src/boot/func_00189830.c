/* func_00189830 -- 52 bytes.
 *
 * A function of the boot executable at 0x00189830; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a string to an unsigned long integer in the given base: calls func_00189620
 * with the current library context.
 */

struct Context;
extern struct Context *D_001CF8E4;
extern unsigned long func_00189620(struct Context *context, const char *str, char **endptr, int base);

unsigned long func_00189830(const char *str, char **endptr, int base)
{
    return func_00189620(D_001CF8E4, str, endptr, base);
}
