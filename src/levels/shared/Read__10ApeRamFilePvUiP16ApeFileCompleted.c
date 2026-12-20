/* Read__10ApeRamFilePvUiP16ApeFileCompleted -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads up to size bytes from the current position of a RAM file into dst,
 * clamped to the bytes remaining, advances the position and reports
 * completion through the optional flag.
 */

extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *base, unsigned int offset);
extern void *memcpy(void *dst, const void *src, unsigned int count);

struct ApeRamFile {
    char pad_000[0x100];                /* 0x000 */
    unsigned int pos_100;               /* 0x100 read position */
    char pad_104[0x14];                 /* 0x104 */
    char *base_118;                     /* 0x118 data base */
    unsigned int end_11C;               /* 0x11C data end */
};

unsigned int Read__10ApeRamFilePvUiP16ApeFileCompleted(struct ApeRamFile *self, void *dst, unsigned int size, unsigned char *completed)
{
    unsigned int n = size;
    unsigned int pos = self->pos_100;
    unsigned int remaining = self->end_11C - pos;
    void *src;

    if (!(n < remaining)) {
        n = remaining;
    }
    src = ApePtrAdd__H1Zv_PX01Ui_PX01(self->base_118, pos);
    memcpy(dst, src, n);
    self->pos_100 += n;
    if (completed) {
        *completed = 1;
    }
    return n;
}
