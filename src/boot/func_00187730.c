/* func_00187730 -- 28 bytes.
 *
 * A function of the boot executable at 0x00187730; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a string to a double: calls func_001895C8 without asking for the
 * end of the number.
 */

extern double func_001895C8(const char *str, char **endptr);

double func_00187730(const char *str)
{
    return func_001895C8(str, 0);
}
