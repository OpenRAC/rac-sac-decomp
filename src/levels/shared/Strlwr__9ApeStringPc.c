/* Strlwr__9ApeStringPc -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lower-cases every character of a string in place and returns the string.
 */

char ToLower__9ApeStringc(char c);

char *Strlwr__9ApeStringPc(char *str)
{
    char *p;

    if (*str) {
        p = str;
        do {
            *p = ToLower__9ApeStringc(*p);
            p++;
        } while (*p);
    }
    return str;
}
