/* StringFileNameCompare__19ApeZipDirectoryNodePCcT1i -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Compares two file names. Mode 1 respects upper and lower case, every other
 * mode ignores it; mode 0 stands for the default, mode 2.
 */

typedef struct ApeZipDirectoryNode ApeZipDirectoryNode;

extern int Strcmp__9ApeStringPCcT1(const char *a, const char *b);
extern int Strcasecmp__9ApeStringPCcT1(const char *a, const char *b);

int StringFileNameCompare__19ApeZipDirectoryNodePCcT1i(ApeZipDirectoryNode *self, const char *a, const char *b, int caseMode)
{
    int mode = caseMode ? caseMode : 2;

    if (mode == 1) {
        return Strcmp__9ApeStringPCcT1(a, b);
    }
    return Strcasecmp__9ApeStringPCcT1(a, b);
}
