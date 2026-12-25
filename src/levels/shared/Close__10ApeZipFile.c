/* Close__10ApeZipFile -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the zip file's own read state current in its directory and closes it.
 * The result of the close, whether the checksum was right, is dropped.
 */

typedef struct ZipCurFile ZipCurFile;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x78];
    ZipCurFile *cur;            /* 0x78 */
} ApeZipDirectoryNode;

typedef struct ApeZipFile {
    char pad_00[0x118];
    ApeZipDirectoryNode *directory; /* 0x118 */
    ZipCurFile *file;           /* 0x11C */
} ApeZipFile;

extern char CloseCurFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);

void Close__10ApeZipFile(ApeZipFile *self)
{
    self->directory->cur = self->file;
    CloseCurFile__19ApeZipDirectoryNode(self->directory);
}
