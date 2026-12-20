/* SeekCurFile__19ApeZipDirectoryNodeUiUc -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the read position of the current zip file: absolute from the start
 * (whence 0), relative to the current position (whence 1) or from the end
 * (whence 2). Other whence values leave the position unchanged.
 */

typedef struct ZipCurFileSeek {
    char pad_00[0x54];
    unsigned int position;      /* 0x54 */
} ZipCurFileSeek;

typedef struct ApeZipDirectoryNodeSeek {
    char pad_00[0x50];
    unsigned int endOffset;     /* 0x50 */
    char pad_54[0x24];
    ZipCurFileSeek *cur;        /* 0x78 */
} ApeZipDirectoryNodeSeek;

void SeekCurFile__19ApeZipDirectoryNodeUiUc(ApeZipDirectoryNodeSeek *self, unsigned int offset, unsigned char whence)
{
    switch (whence) {
    case 1:
        self->cur->position += offset;
        break;
    case 0:
        self->cur->position = offset;
        break;
    case 2:
        self->cur->position = self->endOffset - offset;
        break;
    }
}
