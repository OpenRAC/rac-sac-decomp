/* Strncpy__9ApeStringPcPCci -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies at most n characters of a string. Returns the destination, or
 * null when n is zero.
 */

extern char *strncpy(char *dst, const char *src, unsigned int size);

char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n)
{
    if (n == 0) {
        return 0;
    }
    return strncpy(dst, src, n);
}
