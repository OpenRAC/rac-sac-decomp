/* HashString__19ApeZipDirectoryNodePCc -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hashes a file name without regard to case and returns one of 128 bucket
 * numbers.
 */

typedef struct ApeZipDirectoryNode ApeZipDirectoryNode;

extern const unsigned char _ctype_[];

static __inline__ int ToLower(int c)
{
    return ((_ctype_ + 1)[c] & 1) ? c + 0x20 : c;
}

int HashString__19ApeZipDirectoryNodePCc(ApeZipDirectoryNode *self, const char *name)
{
    int hash = 0;
    int c;

    while ((c = *name++) != 0) {
        hash = hash * 37 + ToLower(c);
    }
    return hash & 0x7F;
}
