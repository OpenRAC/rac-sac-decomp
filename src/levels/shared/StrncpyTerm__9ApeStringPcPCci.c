/* StrncpyTerm__9ApeStringPcPCci -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies at most n - 1 characters, then forces a terminating NUL as the
 * n-th byte of the destination. Returns the destination.
 */

extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);

char *StrncpyTerm__9ApeStringPcPCci(char *dst, const char *src, int n)
{
    Strncpy__9ApeStringPcPCci(dst, src, n - 1);
    dst[n - 1] = 0;
    return dst;
}
