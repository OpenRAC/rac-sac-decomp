/* func_00149DC0 -- 32 bytes.
 *
 * A function of the boot executable at 0x00149DC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prints a line of text with func_00186458, which is puts, and returns 0.
 */

extern int func_00186458(const char *text);

int func_00149DC0(const char *text)
{
    func_00186458(text);
    return 0;
}
