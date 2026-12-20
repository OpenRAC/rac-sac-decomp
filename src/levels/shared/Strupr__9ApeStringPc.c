/* Strupr__9ApeStringPc -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Upper-cases every character of a string in place and returns the string.
 */

char ToUpper__9ApeStringc(char c);

char *Strupr__9ApeStringPc(char *str)
{
    char *p;

    if (*str) {
        p = str;
        do {
            *p = ToUpper__9ApeStringc(*p);
            p++;
        } while (*p);
    }
    return str;
}
