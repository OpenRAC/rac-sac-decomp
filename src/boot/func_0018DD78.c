/* func_0018DD78 -- 52 bytes.
 *
 * A function of the boot executable at 0x0018DD78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a string to a signed long integer in the given base: calls func_0018DB48
 * with the current library context.
 */

struct Context;
extern struct Context *D_001CF8E4;
extern long func_0018DB48(struct Context *context, const char *str, char **endptr, int base);

long func_0018DD78(const char *str, char **endptr, int base)
{
    return func_0018DB48(D_001CF8E4, str, endptr, base);
}
