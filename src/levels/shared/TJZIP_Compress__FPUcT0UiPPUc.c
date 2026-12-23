/* TJZIP_Compress__FPUcT0UiPPUc -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Compresses a buffer: hashes four bytes at each position, writes a match code
 * when the dictionary knows them and the pending raw bytes otherwise. Returns
 * the compressed size.
 */

extern int g_numCollisions;
extern int g_numMatches;
extern int abs(int value);
extern void *memset(void *dst, int value, unsigned int size);
extern int TJZIP_TryDictionaryMatch__FUiPUcT1PPUcPUiT4(unsigned int hash, unsigned char *cur, unsigned char *end,
                                                       unsigned char **dictionary, unsigned int *offset,
                                                       unsigned int *length);
extern void TJZIP_OutputRaw__FPPUcPUcUi(unsigned char **out, unsigned char *src, unsigned int n);
extern void TJZIP_OutputCode__FPPUcUiUi(unsigned char **out, unsigned int offset, unsigned int length);

/* 16-bit folded FNV-1a hash of four bytes. */
static __inline__ unsigned int Hash(unsigned char *p)
{
    unsigned int h = 0x811C9DC5;

    h = (h ^ p[0]) * 0x01000193;
    h = (h ^ p[1]) * 0x01000193;
    h = (h ^ p[2]) * 0x01000193;
    h = (h ^ p[3]) * 0x01000193;
    return (h >> 16) ^ (h & 0xFFFF);
}

unsigned int TJZIP_Compress__FPUcT0UiPPUc(unsigned char *src, unsigned char *dst, unsigned int size,
                                          unsigned char **dictionary)
{
    unsigned int offset;
    unsigned int length;
    unsigned char *base = dst;
    unsigned char *start = src;
    unsigned char *end = start + size - 1;

    g_numCollisions = 0;
    g_numMatches = 0;
    memset(dictionary, 0, 0x40000);
    do {
        if (src + 3 <= end
            && TJZIP_TryDictionaryMatch__FUiPUcT1PPUcPUiT4(Hash(src), src, end, dictionary, &offset, &length)) {
            if (start != src) {
                TJZIP_OutputRaw__FPPUcPUcUi(&dst, start, abs(start - src));
            } else {
                dst[-2] |= 3;
            }
            TJZIP_OutputCode__FPPUcUiUi(&dst, offset, length);
            start = src + length;
            src = start;
        } else {
            src++;
        }
    } while (src <= end);
    if (start != src) {
        TJZIP_OutputRaw__FPPUcPUcUi(&dst, start, abs(start - src));
    }
    return abs(dst - base);
}
