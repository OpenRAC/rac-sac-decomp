/* GetShort__19ApeZipDirectoryNodeRUi -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a little-endian 16-bit value as two bytes; stores it in *out on
 * success and 0 on failure, and returns the status of the last read.
 */

typedef struct ApeZipDirectoryNode ApeZipDirectoryNode;

extern int GetByte__19ApeZipDirectoryNodeRi(ApeZipDirectoryNode *self, int *out);

char GetShort__19ApeZipDirectoryNodeRUi(ApeZipDirectoryNode *self, unsigned int *out)
{
    int b;
    int err;
    unsigned int value;

    err = GetByte__19ApeZipDirectoryNodeRi(self, &b);
    value = b;
    if (err == 1) {
        err = GetByte__19ApeZipDirectoryNodeRi(self, &b);
    }
    value += b << 8;
    if (err == 1) {
        *out = value;
    } else {
        *out = 0;
    }
    return err;
}
