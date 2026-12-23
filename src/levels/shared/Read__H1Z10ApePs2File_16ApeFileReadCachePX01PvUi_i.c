/* Read__H1Z10ApePs2File_16ApeFileReadCachePX01PvUi_i -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads from the file's current position through the cache: copies what the
 * cache holds and refills it in blocks of 32 bytes until the request is
 * satisfied or the file ends. Returns the number of bytes copied.
 */

typedef struct ApePs2File {
    char pad_000[0x100];        /* 0x000 */
    int position;               /* 0x100 */
    char pad_104[0x18];         /* 0x104 */
    int size;                   /* 0x11C */
} ApePs2File;

typedef struct ApeFileReadCache {
    char *buffer;               /* 0x00 */
    int capacity;               /* 0x04 */
    int start;                  /* 0x08 file offset of the first cached byte */
    int end;                    /* 0x0C file offset behind the last one */
} ApeFileReadCache;

extern void *memcpy(void *dst, const void *src, unsigned int size);
extern unsigned int ApeRoundUp__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern int DoRead__10ApePs2FilePvUiUi(ApePs2File *self, void *buf, unsigned int nbytes, unsigned int pos);

static __inline__ unsigned int MinU(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

int Read__H1Z10ApePs2File_16ApeFileReadCachePX01PvUi_i(ApeFileReadCache *self, ApePs2File *file, void *dst, unsigned int size)
{
    char *out = dst;
    int total = 0;
    int pos;
    unsigned int remaining;

    size = MinU(size, file->size - file->position);
    pos = file->position;
    remaining = size;
    while (remaining != 0) {
        int start;
        int got;

        if (pos >= self->start && pos < self->end) {
            unsigned int n = MinU(self->end - pos, remaining);

            memcpy(out, self->buffer + (pos - self->start), n);
            remaining -= n;
            out += n;
            total += n;
            pos += n;
        }
        if (remaining == 0) {
            break;
        }
        start = pos / 32 * 32;
        size = self->capacity;
        if (file->size - pos < (int)size) {
            size = file->size - pos;
        }
        size = ApeRoundUp__H1ZUi_X01Ui_X01(size + (pos - start), 32);
        got = DoRead__10ApePs2FilePvUiUi(file, self->buffer,
                                         MinU(size, self->capacity), start);
        if (got == 0) {
            break;
        }
        self->start = start;
        self->end = start + got;
    }
    return total;
}
