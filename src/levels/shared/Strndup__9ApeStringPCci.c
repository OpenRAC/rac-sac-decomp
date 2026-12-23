/* Strndup__9ApeStringPCci -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a newly allocated copy of at most the given number of characters of a
 * string, terminated with a zero byte.
 */

extern int Strlen__9ApeStringPCc(const char *s);
extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

char *Strndup__9ApeStringPCci(const char *s, int n)
{
    int length = Strlen__9ApeStringPCc(s);
    char *copy;

    if (n < length) {
        length = n;
    }
    copy = _Alloc__6ApeMemUi10ApeMemPooli(length + 1, 0, 16);
    Strncpy__9ApeStringPcPCci(copy, s, length);
    copy[length] = '\0';
    return copy;
}
