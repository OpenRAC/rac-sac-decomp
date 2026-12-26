/* GetExtension__7ApeFilePCc -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the text after the last dot of a file name. Returns the whole name
 * when it has no dot, and 0 without a name or when the dot is the first character.
 */

extern int Strlen__9ApeStringPCc(const char *s);

const char *GetExtension__7ApeFilePCc(const char *name)
{
    int i;

    if (name == 0) {
        return 0;
    }
    for (i = Strlen__9ApeStringPCc(name); i >= 0; i--) {
        if (name[i] == '.') {
            break;
        }
    }
    if (i == 0) {
        return 0;
    }
    return &name[i] + 1;
}
