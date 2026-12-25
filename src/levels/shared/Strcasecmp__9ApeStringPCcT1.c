/* Strcasecmp__9ApeStringPCcT1 -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Compares two strings without regard to case. Returns -1 or 1 at the
 * first differing character, otherwise 0. Both characters are converted
 * again for the second comparison.
 */

extern int ToLower__9ApeStringc(char c);

int Strcasecmp__9ApeStringPCcT1(const char *a, const char *b)
{
    int i;

    for (i = 0; a[i] != 0 || b[i] != 0; i++) {
        if (ToLower__9ApeStringc(a[i]) < ToLower__9ApeStringc(b[i])) {
            return -1;
        }
        if (ToLower__9ApeStringc(a[i]) > ToLower__9ApeStringc(b[i])) {
            return 1;
        }
    }
    return 0;
}
