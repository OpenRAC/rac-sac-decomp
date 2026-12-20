/* GetLong__19ApeZipDirectoryNodeRUi -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a little-endian 32-bit value as four bytes; stores it in *out on
 * success and 0 on failure, and returns the status of the last read.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetShort__19ApeZipDirectoryNodeRUi.c.
 */

typedef struct ApeZipDirectoryNode ApeZipDirectoryNode;

extern int GetByte__19ApeZipDirectoryNodeRi(ApeZipDirectoryNode *self, int *out);

char GetLong__19ApeZipDirectoryNodeRUi(ApeZipDirectoryNode *self, unsigned int *out)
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
        err = GetByte__19ApeZipDirectoryNodeRi(self, &b);
    }
    value += b << 16;
    if (err == 1) {
        err = GetByte__19ApeZipDirectoryNodeRi(self, &b);
    }
    value += b << 24;
    if (err == 1) {
        *out = value;
    } else {
        *out = 0;
    }
    return err;
}
