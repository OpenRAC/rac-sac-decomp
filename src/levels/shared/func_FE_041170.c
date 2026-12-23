/* func_FE_041170 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a string with its capital letters turned into small ones.
 */

extern unsigned int strlen(const char *s);

void func_FE_041170(const char *source, char *out)
{
    unsigned int size = strlen(source) + 1;
    unsigned int i;

    for (i = 0; i < size - 1 && source[i] != '\0'; i++) {
        if (source[i] >= 'A' && source[i] <= 'Z')
            out[i] = source[i] + ('a' - 'A');
        else
            out[i] = source[i];
    }
    out[size - 1] = '\0';
}
