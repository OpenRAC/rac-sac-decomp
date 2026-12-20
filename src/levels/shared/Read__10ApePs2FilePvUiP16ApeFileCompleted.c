/* Read__10ApePs2FilePvUiP16ApeFileCompleted -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads through the file's read cache at the current position, advances the
 * position by the number of bytes read and reports completion through the
 * optional flag.
 */

struct ApePs2File {
    char pad_000[0x100];                /* 0x000 */
    unsigned int pos_100;               /* 0x100 read position */
    char pad_104[0x20];                 /* 0x104 */
    /* 0x124: embedded read cache object */
};

extern int Read__H1Z10ApePs2File_16ApeFileReadCachePX01PvUi_i(void *cache, struct ApePs2File *self, void *dst, unsigned int size);

int Read__10ApePs2FilePvUiP16ApeFileCompleted(struct ApePs2File *self, void *dst, unsigned int size, unsigned char *completed)
{
    int n;

    n = Read__H1Z10ApePs2File_16ApeFileReadCachePX01PvUi_i((char *)self + 0x124, self, dst, size);
    self->pos_100 += n;
    if (completed) {
        *completed = 1;
    }
    return n;
}
