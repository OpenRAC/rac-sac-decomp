/* NormalizeFilename__19ApeZipDirectoryNodePCc -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a path into a shared scratch buffer with backslashes turned into
 * forward slashes, then returns the part after the first marker string, or
 * the start of the buffer when the marker is absent.
 */

extern int Strlen__9ApeStringPCc(const char *s);
extern char *Strstr__9ApeStringPCcT1(const char *haystack, const char *needle);
extern char D_FE_00229108[];
extern const char D_FE_00130580[];

char *NormalizeFilename__19ApeZipDirectoryNodePCc(void *self, const char *path)
{
    char *found;
    int i = 0;

    while (i < Strlen__9ApeStringPCc(path)) {
        const char *src = path + i;

        if (*src == '\\') {
            D_FE_00229108[i] = '/';
        } else {
            D_FE_00229108[i] = *src;
        }
        i++;
    }
    D_FE_00229108[Strlen__9ApeStringPCc(path)] = 0;
    found = Strstr__9ApeStringPCcT1(D_FE_00229108, D_FE_00130580);
    return (found != 0) ? found + 2 : D_FE_00229108;
}
