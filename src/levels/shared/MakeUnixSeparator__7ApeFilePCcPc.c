/* MakeUnixSeparator__7ApeFilePCcPc -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a path into the output buffer, turning each backslash into a
 * forward slash. The output is written backwards from the terminator, and
 * the output pointer is returned.
 */

extern unsigned int Strlen__9ApeStringPCc(const char *s);

char *MakeUnixSeparator__7ApeFilePCcPc(const char *path, char *out)
{
    int i;
    int len;

    len = Strlen__9ApeStringPCc(path);
    i = len;
    if (i != -1) {
        do {
            if (path[i] == '\\')
                out[i] = '/';
            else
                out[i] = path[i];
            i--;
        } while (i != -1);
    }
    return out;
}
