/* func_00176140 -- 92 bytes.
 *
 * A function of the boot executable at 0x00176140; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up an active symbol by name in the loaded modules: computes the 16-bit
 * key of the name, 31 times the key so far plus the next character, and returns
 * the value that func_00174F60 finds, or 0.
 */

extern unsigned int func_00174F60(const char *name, unsigned short key);

unsigned int func_00176140(const char *name)
{
    const char *s;
    unsigned short key = 0;

    for (s = name; *s; s++)
        key = key * 31 + *s;
    return func_00174F60(name, key);
}
